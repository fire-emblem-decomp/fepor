"""replay native gc/2.7 allocation graphs without the gdb capture path."""
import argparse as ARGPARSE
import hashlib as HASHLIB
import json as JSON
from pathlib import Path as PATH
import re as RE
import subprocess as SUBPROCESS
import regalloc_sim as SIM


def require(VALUE, MESSAGE):
  if not VALUE:
    raise ValueError(MESSAGE)


def parse_native(TEXT, FUNCTION, CLS):
  require(CLS in {'gpr','fpr'},'unsupported register class')
  SECTIONS=RE.split(r'^MWDBG ==== function (\S+)\s*$',TEXT,flags=RE.M)
  MATCHES=[SECTIONS[I+1] for I in range(1,len(SECTIONS),2) if SECTIONS[I]==FUNCTION]
  require(len(MATCHES)==1,'expected exactly one function trace: '+FUNCTION)
  TEXT=MATCHES[0]
  LABEL='GPR' if CLS=='gpr' else 'FPR'
  LETTER='r' if CLS=='gpr' else 'f'
  HEADERS=list(RE.finditer(r'^MWDBG ---- GRAPH \(before simplify\) class=\d+\('+LABEL+r'\) K=(\d+) virt=(\d+)\.\.(\d+) first_fe=(\d+) last_temp=(\d+)\s*$',TEXT,RE.M))
  require(len(HEADERS)==1,'expected one '+LABEL+' graph; spills/repeated passes are unsupported')
  HEADER=HEADERS[0]
  END=RE.search(r'^MWDBG ====|^MWDBG ---- GRAPH',TEXT[HEADER.end():],RE.M)
  GRAPH=TEXT[HEADER.end():HEADER.end()+END.start()] if END else TEXT[HEADER.end():]
  NODES={}
  for LINE in GRAPH.splitlines():
    if not LINE.startswith('MWDBG node '):
      continue
    MATCH=RE.fullmatch('MWDBG node '+LETTER+r'(\d+) name=(.*?) deg=(\d+) cost=(\d+) flags=([0-9a-fA-F]+)(?: coalesced-into=(\d+))?(?: absorbed)? nb\((\d+)\)=\{([\d ]*)\}',LINE)
    require(MATCH is not None,'unsupported graph row: '+LINE)
    VREG=int(MATCH[1]);NEIGHBORS=[int(VALUE) for VALUE in MATCH[8].split()]
    require(VREG not in NODES,'duplicate graph node')
    require(int(MATCH[3])==int(MATCH[7])==len(NEIGHBORS)==len(set(NEIGHBORS)),'invalid neighbor count')
    require(int(HEADER[2])<=VREG<=int(HEADER[3]),'node outside graph range')
    ALIAS=int(MATCH[6]) if MATCH[6] is not None else None
    NODES[VREG]={'name':'' if MATCH[2]=='-' else MATCH[2],'nb':NEIGHBORS,'cost':int(MATCH[4]),'flags':'fCoalesced' if ALIAS is not None else '', 'native_flags':MATCH[5],'alias':ALIAS}
  require(bool(NODES),'empty graph')
  COLORS=[]
  for LINE in GRAPH.splitlines():
    if not LINE.startswith('MWDBG color '):
      continue
    # native color rows use r for both register classes.
    MATCH=RE.match(r'MWDBG color [rf](\d+) \(.*?\) -> (\d+) ',LINE)
    require(MATCH is not None,'unsupported color row: '+LINE)
    VREG,PHYSICAL=map(int,MATCH.groups())
    require(VREG in NODES and NODES[VREG]['alias'] is None and 'phys' not in NODES[VREG],'invalid/duplicate colored node')
    require(0<=PHYSICAL<32,'invalid physical register')
    NODES[VREG]['phys']=PHYSICAL;COLORS.append(VREG)
  ACTIVE=SIM.base_order(NODES)
  require(set(COLORS)==set(ACTIVE),'incomplete observed coloring')
  for VREG,NODE in NODES.items():
    require(all(NEIGHBOR<32 or NEIGHBOR in NODES for NEIGHBOR in NODE['nb']),'missing virtual neighbor')
    if NODE['alias'] is not None:
      TARGET=NODE['alias'];VISITED={VREG}
      while TARGET>=32:
        require(TARGET in NODES and TARGET not in VISITED,'invalid alias chain')
        VISITED.add(TARGET)
        ROOT=NODES[TARGET]
        if ROOT['alias'] is None:
          TARGET=ROOT['phys'];break
        TARGET=ROOT['alias']
      require(0<=TARGET<32,'invalid alias register')
      NODE['phys']=TARGET
  ROLES={}
  for MATCH in RE.finditer(r'^MWDBG vreg '+LETTER+r'(\d+) = (.*?) \((param|local|fe-temp)\)\s*$',TEXT,RE.M):
    VREG=int(MATCH[1])
    require(VREG not in ROLES,'duplicate vreg declaration')
    ROLES[VREG]={'param':'param','local':'local','fe-temp':'temp'}[MATCH[3]]
  for VREG,NODE in NODES.items():
    ROLES.setdefault(VREG,'temp' if NODE['name'].startswith('@') else 'be')
  return {'function':FUNCTION,'class':CLS,'k':int(HEADER[1]),'first_fe':int(HEADER[4]),'nodes':NODES,'observed_order':COLORS,'roles':ROLES}


def replay(GRAPH, PINS=()):
  MODEL=SIM.Model(GRAPH['nodes'],GRAPH['class'],GRAPH['k'],PINS)
  ORDER=SIM.base_order(GRAPH['nodes'])
  SEQUENCE,COLORS=MODEL.colour(ORDER)
  WRONG=[VREG for VREG in ORDER if COLORS[VREG]!=GRAPH['nodes'][VREG]['phys']]
  require(SEQUENCE==GRAPH['observed_order'] and not WRONG,'model does not reproduce observed order/colors; predictions refused')
  return MODEL,ORDER


def targets(GRAPH, SPECIFICATION, FREEZE):
  NODES=GRAPH['nodes'];ACTIVE=SIM.base_order(NODES)
  LETTER='r' if GRAPH['class']=='gpr' else 'f'
  RESULT={VREG:NODES[VREG]['phys'] for VREG in ACTIVE} if FREEZE else {}
  SELECTED=set()
  for ITEM in filter(None,SPECIFICATION.split(',')):
    require(ITEM.count('=')==1,'expected web=register')
    KEY,VALUE=ITEM.split('=')
    MATCH=RE.fullmatch(LETTER+r'?(\d+)',VALUE)
    require(MATCH is not None and int(MATCH[1])<32,'invalid target register')
    if RE.fullmatch(r'[rf]\d+',KEY):
      require(KEY[0]==LETTER,'target belongs to the wrong register class')
      WEB=int(KEY[1:])
    else:
      MATCHES=[VREG for VREG in ACTIVE if NODES[VREG]['name']==KEY]
      require(len(MATCHES)==1,'unknown or ambiguous web: '+KEY)
      WEB=MATCHES[0]
    require(WEB in ACTIVE and WEB not in SELECTED,'inactive or duplicate target web')
    SELECTED.add(WEB);RESULT[WEB]=int(MATCH[1])
  return RESULT


def capture(SOURCE, FUNCTION, DIRECTORY, FLAGS):
  SOURCE_HASH=HASHLIB.sha256(SOURCE.read_bytes()).hexdigest()
  NATIVE=DIRECTORY/'native';STOCK=DIRECTORY/'stock'
  NATIVE.mkdir();STOCK.mkdir()
  COMMAND=['tools/mwcc_dbg.sh','-d','vg','-f',FUNCTION,'-O',str(NATIVE),'-x',FLAGS,str(SOURCE)]
  RUN=SUBPROCESS.run(COMMAND,capture_output=True,text=True)
  TEXT=RUN.stdout+RUN.stderr
  (DIRECTORY/'native.log').write_text(TEXT)
  require(RUN.returncode==0,'native compilation failed; see '+str(DIRECTORY/'native.log'))
  OBJECT=STOCK/(SOURCE.stem+'.o')
  SIM.compile_obj(str(SOURCE),str(OBJECT),'2.7',FLAGS)
  require(HASHLIB.sha256(SOURCE.read_bytes()).hexdigest()==SOURCE_HASH,'source changed during capture')
  OBSERVED=NATIVE/OBJECT.name
  require(OBSERVED.is_file() and OBSERVED.read_bytes()==OBJECT.read_bytes(),'complete stock/instrumented object identity failed')
  return TEXT,{'source_sha256':SOURCE_HASH,'object_sha256':HASHLIB.sha256(OBJECT.read_bytes()).hexdigest(),'command':COMMAND,'stock_compiler_sha256':HASHLIB.sha256(PATH('build/compilers/GC/2.7/mwcceppc.exe').read_bytes()).hexdigest(),'native_wrapper_sha256':HASHLIB.sha256(PATH('tools/mwcc_dbg.sh').read_bytes()).hexdigest(),'stock_instrumented_complete_object_identical':True}


def main():
  PARSER=ARGPARSE.ArgumentParser(description=__doc__)
  PARSER.add_argument('function')
  PARSER.add_argument('source',type=PATH)
  PARSER.add_argument('--out',type=PATH,required=True,help='new output directory; existing paths are refused')
  PARSER.add_argument('--cls',choices=['gpr','fpr'],default='gpr')
  PARSER.add_argument('--cflags',default='')
  PARSER.add_argument('--want',default='',help='manual targets, e.g. X=28,r37=30; no automatic DOL mapping')
  PARSER.add_argument('--freeze-others',action='store_true',help='also retain every other observed physical register')
  PARSER.add_argument('--budget',type=float,default=3)
  PARSER.add_argument('--max-moves',type=int,default=2)
  ARGS=PARSER.parse_args()
  require(ARGS.budget>0 and ARGS.max_moves>=0,'invalid search limits')
  ARGS.out.mkdir(parents=True,exist_ok=False)
  TEXT,REPORT=capture(ARGS.source,ARGS.function,ARGS.out,ARGS.cflags)
  GRAPH=parse_native(TEXT,ARGS.function,ARGS.cls)
  LETTER='r' if ARGS.cls=='gpr' else 'f'
  PINS=SIM.detect_pins(SIM.function_body(ARGS.source.read_text(),ARGS.function),LETTER)
  MODEL,ORDER=replay(GRAPH,PINS)
  REPORT.update(graph=GRAPH,source=str(ARGS.source),pins=sorted(PINS),model_fidelity=True)
  WANTS=targets(GRAPH,ARGS.want,ARGS.freeze_others)
  if WANTS:
    RESULT=SIM.search(MODEL,ORDER,GRAPH['roles'],{WEB:('exact',REGISTER) for WEB,REGISTER in WANTS.items()},ARGS.max_moves,ARGS.budget,8)
    REPORT['search']={KEY:VALUE for KEY,VALUE in RESULT.items() if KEY!='sat'}
    REPORT['targets']=WANTS
    print('manual targets: '+str(RESULT['base'])+'/'+str(RESULT['full'])+'; simulated '+str(RESULT['nsim'])+' orders; budget hit: '+str(RESULT['trunc']))
    for SCORE,MOVES,NEW_ORDER in RESULT['results'][:8]:
      print('prediction '+str(SCORE)+'/'+str(RESULT['full'])+': '+str(MOVES))
  REPORT['status']='diagnostic only; no matching or integration acceptance'
  (ARGS.out/'graph.json').write_text(JSON.dumps(REPORT,indent=2)+'\n')
  print('PASS complete object identity and exact '+GRAPH['class']+' coloring replay: '+str(len(ORDER))+' active webs')


if __name__=='__main__':
  try:
    main()
  except (ValueError,FileExistsError) as ERROR:
    raise SystemExit(str(ERROR))
