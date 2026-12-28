#include "musyx/assert.h"
#include "musyx/hardware.h"
#include "musyx/aramdma.h"
#include "musyx/musyx.h"
#include "musyx/platform.h"
#include "musyx/sal.h"
#include "musyx/synthdata.h"

// TODO: Platform specific rewrites

typedef struct STREAM_BUFFER {
  // total size: 0x10
  struct STREAM_BUFFER* next; // offset 0x0, size 0x4
  unsigned long aram;         // offset 0x4, size 0x4
  unsigned long length;       // offset 0x8, size 0x4
  unsigned long allocLength;  // offset 0xC, size 0x4
} STREAM_BUFFER;

#if MUSY_TARGET == MUSY_TARGET_DOLPHIN
#include <dolphin/ar.h>
// fe9: the arq declarations are in dolphin/ar.h here
// #include <dolphin/arq.h>
#include <dolphin/os.h>

// 1.5 Patch 3 (note 52): out-of-order completion of queued transfers could hang, so transfers are
// queued per priority and matched by request
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
typedef struct ARAMTransferJob {
  // total size: 0x28
  ARQRequest arq;        // offset 0x0, size 0x20
  // fe9: size_t as in aramdma.h
  void (*callback)(size_t); // offset 0x20, size 0x4
  unsigned long user;    // offset 0x24, size 0x4
} ARAMTransferJob;

typedef struct ARAMTransferQueue {
  // total size: 0x284
  ARAMTransferJob queue[16]; // offset 0x0, size 0x280
  vu8 write;                 // offset 0x280, size 0x1
  vu8 valid;                 // offset 0x281, size 0x1
} ARAMTransferQueue;
#endif

static u32 aramTop; // size: 0x4
#if MUSY_VERSION <= MUSY_VERSION_CHECK(2, 0, 0)
static u32 aramWrite; // size: 0x4
#define ARAM_WRITE aramWrite
#else
#define ARAM_WRITE ai->aramWrite
#endif
static u32 aramStream;                        // size: 0x4
// 1.5 Patch 2 (note 43): sample data upload callback
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 2)
static void* (*aramUploadCallback)(u32, u32); // size: 0x4
static u32 aramUploadChunkSize;               // size: 0x4
#endif

#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
static ARAMTransferQueue aramQueueLo;
static ARAMTransferQueue aramQueueHi;
#else
static ARQRequest aramQueue[16];
static vu8 aramQueueWrite;
static vu8 aramQueueValid;
#endif

static STREAM_BUFFER aramStreamBuffers[HW_MAX_STREAM_BUFFERS];
static STREAM_BUFFER* aramUsedStreamBuffers;
static STREAM_BUFFER* aramFreeStreamBuffers;
static STREAM_BUFFER* aramIdleStreamBuffers;

static void InitStreamBuffers();

#if MUSY_VERSION < MUSY_VERSION_CHECK(1, 5, 3)
static void aramQueueInit() { aramQueueWrite = aramQueueValid = 0; }

static void aramQueueCallback() { --aramQueueValid; }

void aramUploadData(void* mram, u32 aram, u32 len, u32 highPrio) {
  int old; // r30

  while (aramQueueValid >= 16) {
  }

  old = OSDisableInterrupts();
  aramQueue[aramQueueWrite].owner = 42;
  aramQueue[aramQueueWrite].type = 0;
  aramQueue[aramQueueWrite].priority = highPrio != 0 ? 1 : 0;
  aramQueue[aramQueueWrite].source = (u32)mram;
  aramQueue[aramQueueWrite].dest = aram;
  aramQueue[aramQueueWrite].length = len;
  aramQueue[aramQueueWrite].callback = aramQueueCallback;
  ARQPostRequest(&aramQueue[aramQueueWrite], aramQueue[aramQueueWrite].owner,
                 aramQueue[aramQueueWrite].type, aramQueue[aramQueueWrite].priority,
                 aramQueue[aramQueueWrite].source, aramQueue[aramQueueWrite].dest,
                 aramQueue[aramQueueWrite].length, aramQueue[aramQueueWrite].callback);
  ++aramQueueValid;
  aramQueueWrite = (aramQueueWrite + 1) % 16;
  OSRestoreInterrupts(old);
}

void aramSyncTransferQueue() {
  while (aramQueueValid != 0) {
  }
}
#else
static void aramQueueInit() {
  aramQueueLo.write = aramQueueLo.valid = 0;
  aramQueueHi.write = aramQueueHi.valid = 0;
}

static void aramQueueCallback(unsigned long ptr) {
  u32 i;                        // r31
  ARQRequest* arq;              // r29
  ARAMTransferQueue* aramQueue; // r30

  arq = (ARQRequest*)ptr;
  aramQueue = arq->priority == 1 ? &aramQueueHi : &aramQueueLo;

  for (i = 0; i < 16; ++i) {
    if (arq == &aramQueue->queue[i].arq && aramQueue->queue[i].callback) {
      aramQueue->queue[i].callback(aramQueue->queue[i].user);
    }
  }

  --aramQueue->valid;
}

void aramUploadData(void* mram, u32 aram, u32 len, u32 highPrio, void (*callback)(size_t),
                    u32 user) {
  ARAMTransferQueue* aramQueue; // r31
  int old;                      // r30

  aramQueue = highPrio != 0 ? &aramQueueHi : &aramQueueLo;

  for (;;) {
    old = OSDisableInterrupts();
    if (aramQueue->valid < 16) {
      aramQueue->queue[aramQueue->write].arq.owner = 42;
      aramQueue->queue[aramQueue->write].arq.type = 0;
      aramQueue->queue[aramQueue->write].arq.priority = highPrio != 0 ? 1 : 0;
      aramQueue->queue[aramQueue->write].arq.source = (u32)mram;
      aramQueue->queue[aramQueue->write].arq.dest = aram;
      aramQueue->queue[aramQueue->write].arq.length = len;
      aramQueue->queue[aramQueue->write].arq.callback = aramQueueCallback;
      aramQueue->queue[aramQueue->write].callback = callback;
      aramQueue->queue[aramQueue->write].user = user;
      ARQPostRequest(&aramQueue->queue[aramQueue->write].arq,
                     aramQueue->queue[aramQueue->write].arq.owner,
                     aramQueue->queue[aramQueue->write].arq.type,
                     aramQueue->queue[aramQueue->write].arq.priority,
                     aramQueue->queue[aramQueue->write].arq.source,
                     aramQueue->queue[aramQueue->write].arq.dest,
                     aramQueue->queue[aramQueue->write].arq.length,
                     aramQueue->queue[aramQueue->write].arq.callback);
      ++aramQueue->valid;
      aramQueue->write = (aramQueue->write + 1) % 16;
      OSRestoreInterrupts(old);
      return;
    }
    OSRestoreInterrupts(old);
  }
}

void aramSyncTransferQueue() {
  while (aramQueueLo.valid != 0) {
  }
}
#endif

void aramInit(unsigned long length) {
  signed short* tmpMem;   // r30
  unsigned long i;        // r29
  unsigned long aramBase; // r28
#line 173
  MUSY_ASSERT_MSG(length > sizeof(s16) * 640, "ARAM size is too small");

  aramBase = ARGetBaseAddress();

#if MUSY_VERSION <= MUSY_VERSION_CHECK(2, 0, 1)
  tmpMem = (s16*)salMalloc(sizeof(s16) * 640);
#else
  tmpMem = (s16*)salMallocPhysical(sizeof(s16) * 640);
#endif
#line 182
  MUSY_ASSERT_MSG(tmpMem != NULL, "Could not allocate temporary storage");

  for (i = 0; i < 640; ++i) {
    tmpMem[i] = 0;
  }

  DCFlushRange(tmpMem, sizeof(s16) * 640);
  aramQueueInit();
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
  aramUploadData(tmpMem, aramBase, sizeof(s16) * 640, 0, NULL, 0);
#else
  aramUploadData(tmpMem, aramBase, sizeof(s16) * 640, 0);
#endif
  aramSyncTransferQueue();
  salFree(tmpMem);
  aramTop = aramBase + length;
  if (aramTop > ARGetSize()) {
    aramTop = ARGetSize();
  }

#if MUSY_VERSION <= MUSY_VERSION_CHECK(2, 0, 0)
  aramWrite = aramBase + sizeof(s16) * 640;
#endif
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 2)
  aramUploadCallback = NULL;
#endif
  InitStreamBuffers();
  MUSY_DEBUG("MusyX ARAM handler initialized\n");
}

void aramExit() {}

unsigned long aramGetZeroBuffer() { return ARGetBaseAddress(); }

#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
unsigned long aramGetFirstUserAddress() { return ARGetBaseAddress() + 0x500; }

unsigned long aramGetUserBytes(unsigned long totalBytes) { return totalBytes - 0x500; }
#endif

#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 2)
void aramSetUploadCallback(void* (*callback)(unsigned long, unsigned long),
                           unsigned long chunckSize) {
  unsigned long acs; // r30

  if (callback != NULL) {
    chunckSize = (chunckSize + 31) & ~31;
    acs = ARQGetChunkSize();
    aramUploadChunkSize = chunckSize < acs ? acs : chunckSize;
  }

  aramUploadCallback = callback;
}
#endif

#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 2)
u32 aramGetAvailableBytes(ARAMInfo* ai) {
  if (ai->aramBase == aramGetFirstUserAddress()) {
    return aramStream - ai->aramWrite;
  }
  return ai->aramTop - ai->aramWrite;
}
#endif

void* aramStoreData(void* src, unsigned long len
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                    ,
                    ARAMInfo* ai
#endif
) {
  unsigned long addr;    // r26
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 2)
  void* buffer;          // r27
  unsigned long blkSize; // r30
#endif
  len = (len + 31) & ~31;
#if MUSY_VERSION <= MUSY_VERSION_CHECK(2, 0, 0)
#line 266
  MUSY_ASSERT_MSG(aramWrite + len <= aramStream, "Data will not fit in remaining ARAM space");
#elif MUSY_VERSION == MUSY_VERSION_CHECK(2, 0, 1)
  MUSY_ASSERT_MSG(ai->aramWrite + len <= aramStream, "Data will not fit in remaining ARAM space");
  ARGetBaseAddress();
#else
  if (ai->aramBase == aramGetFirstUserAddress()) {
    MUSY_ASSERT_MSG(ai->aramWrite + len <= aramStream, "Data will not fit in remaining ARAM space");
    if ((ai->aramWrite + len) > aramStream) {
      return NULL;
    }
  } else {
    MUSY_ASSERT_MSG(ARAM_WRITE + len <= ai->aramTop, "Data will not fit in remaining ARAM space");
    if ((ai->aramWrite + len) > ai->aramTop) {
      return NULL;
    }
  }
#endif
#if MUSY_VERSION < MUSY_VERSION_CHECK(1, 5, 2)
#ifdef MUSY_BUILD_DEBUG
  MUSY_DEBUG("Uploading %d bytes to ARAM from %08x to %08x...\n", len, src, aramWrite);
#endif
  MUSY_ASSERT_MSG(!((u32)src & 31), "MRAM address is not aligned properly");
  DCFlushRange(src, len);
  aramUploadData(src, aramWrite, len, 0);
  addr = aramWrite;
  aramWrite += len;
  return (void*)addr;
#else
  addr = ARAM_WRITE;
  if (aramUploadCallback == NULL) {
#line 276
    MUSY_ASSERT_MSG(!((u32)src & 31), "MRAM address is not aligned properly");
    DCFlushRange(src, len);
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
    aramUploadData(src, ARAM_WRITE, len, 0, NULL, 0);
#else
    aramUploadData(src, ARAM_WRITE, len, 0);
#endif
    ARAM_WRITE += len;
    return (void*)addr;
  }

  while (len != 0) {
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
    aramSyncTransferQueue();
#endif
    blkSize = len >= aramUploadChunkSize ? aramUploadChunkSize : len;
    buffer = (void*)aramUploadCallback((u32)src, blkSize);
#line 297
    MUSY_ASSERT_MSG(!((u32)buffer & 31), "MRAM address is not aligned properly");
    DCFlushRange(buffer, blkSize);

#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
    aramUploadData(buffer, ARAM_WRITE, blkSize, 0, NULL, 0);
#else
    aramUploadData(buffer, ARAM_WRITE, blkSize, 0);
#endif
    len -= blkSize;
    ARAM_WRITE += blkSize;
    src = (void*)((u32)src + blkSize);
  }

  return (void*)addr;
#endif
}

void aramRemoveData(void* aram, unsigned long len
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                    ,
                    ARAMInfo* ai
#endif
) {
  len = (len + 31) & ~31;
  ARAM_WRITE -= len;
#line 328
  MUSY_ASSERT_MSG((u32)aram == ARAM_WRITE,
                  "Current ARAM address does not match originally allocated one");
}

static void InitStreamBuffers() {
  unsigned long i; // r31
  aramUsedStreamBuffers = NULL;
  aramFreeStreamBuffers = NULL;
  aramIdleStreamBuffers = aramStreamBuffers;
  for (i = 1; i < HW_MAX_STREAM_BUFFERS; ++i) {
    aramStreamBuffers[i - 1].next = &aramStreamBuffers[i];
  }
  aramStreamBuffers[i - 1].next = NULL;
  aramStream = aramTop;
}

unsigned char aramAllocateStreamBuffer(unsigned long len) {
  STREAM_BUFFER* sb;     // r30
  STREAM_BUFFER* oSb;    // r31
  STREAM_BUFFER* lastSb; // r28
  u32 minLen;            // r27

  len = (len + 31) & ~31;
  lastSb = oSb = NULL;
  minLen = -1;

  for (sb = aramFreeStreamBuffers; sb != NULL; lastSb = sb, sb = sb->next) {
    if (sb->allocLength == len) {
      oSb = sb;
      break;
    }

    if (sb->allocLength > len && minLen > sb->allocLength) {
      oSb = sb;
      minLen = sb->allocLength;
    }
  }

  if (oSb == NULL) {
    if (aramIdleStreamBuffers != NULL && aramStream - len >=
#if MUSY_VERSION <= MUSY_VERSION_CHECK(2, 0, 0)
                                             aramWrite
#else
                                             dataARAMDefaultGetInfo()->aramWrite
#endif
    ) {
      oSb = aramIdleStreamBuffers;
      aramIdleStreamBuffers = oSb->next;
      oSb->allocLength = len;
      oSb->length = len;
      aramStream -= len;
      oSb->aram = aramStream;
      oSb->next = aramUsedStreamBuffers;
      aramUsedStreamBuffers = oSb;
    }
  } else {
    if (lastSb != NULL) {
      lastSb->next = oSb->next;
    } else {
      aramFreeStreamBuffers = oSb->next;
    }

    oSb->length = len;
    oSb->next = aramUsedStreamBuffers;
    aramUsedStreamBuffers = oSb;
  }

  if (oSb == NULL) {
    MUSY_DEBUG("No stream buffer slots available or ARAM.\n\n");
    return HW_STREAM_BUFFER_INVALID;
  }

  return (oSb - aramStreamBuffers);
}

// fe9: size_t as in aramdma.h (same code as unsigned long)
size_t aramGetStreamBufferAddress(unsigned char id, size_t* len) {
#line 467
  MUSY_ASSERT_MSG(id != HW_STREAM_BUFFER_INVALID, "Stream buffer ID is invalid");

  if (len != NULL) {
    *len = aramStreamBuffers[id].length;
  }

  return aramStreamBuffers[id].aram;
}

void aramFreeStreamBuffer(unsigned char id) {
  struct STREAM_BUFFER* fSb;    // r30
  struct STREAM_BUFFER* sb;     // r31
  struct STREAM_BUFFER* lastSb; // r29
  struct STREAM_BUFFER* nextSb; // r27
  unsigned long minAddr;        // r28

  MUSY_ASSERT_MSG(id != HW_STREAM_BUFFER_INVALID, "Stream buffer ID is invalid");
  fSb = &aramStreamBuffers[id];
  lastSb = NULL;
  sb = aramUsedStreamBuffers;

  while (sb != NULL) {
    if (sb == fSb) {
      if (lastSb != NULL) {
        lastSb->next = fSb->next;
      } else {
        aramUsedStreamBuffers = fSb->next;
      }
      break;
    } else {
      lastSb = sb;
      sb = sb->next;
    }
  }

  if (fSb->aram == aramStream) {
    fSb->next = aramIdleStreamBuffers;
    aramIdleStreamBuffers = fSb;
    minAddr = -1;
    sb = aramUsedStreamBuffers;
    while (sb != NULL) {
      if (sb->aram <= minAddr) {
        minAddr = sb->aram;
      }
      sb = sb->next;
    }

    lastSb = NULL;
    sb = aramFreeStreamBuffers;
    while (sb != NULL) {
      nextSb = sb->next;
      if (sb->aram < minAddr) {
        if (lastSb != NULL) {
          lastSb->next = sb->next;
        } else {
          aramFreeStreamBuffers = sb->next;
        }

        sb->next = aramIdleStreamBuffers;
        aramIdleStreamBuffers = sb;
      }
      sb = nextSb;
    }

    aramStream = minAddr != -1 ? minAddr : aramTop;
    return;
  }
  fSb->next = aramFreeStreamBuffers;
  aramFreeStreamBuffers = fSb;
}

#elif MUSY_TARGET == MUSY_TARGET_PC
#include <string.h>
#ifdef PORT_AURORA
#include <dolphin/arq.h>
#endif

typedef struct PCSampleAllocation {
  struct PCSampleAllocation* next;
#ifdef PORT_AURORA
  u32 offset;
  u32 length;
#endif
  unsigned char data[];
} PCSampleAllocation;
static PCSampleAllocation* pcSamples;
static struct {
  void* data;
  size_t length;
} pcStreams[HW_MAX_STREAM_BUFFERS];
static ARAMUploadCallback pcUploadCallback;
static u32 pcUploadChunk;

#ifdef PORT_AURORA
static u8 *ARAM_STORAGE;
static u32 ARAM_LIMIT;

static void *allocate_aram(u32 LENGTH) {
  if (LENGTH > UINT32_MAX - 31) {
    return NULL;
  }
  LENGTH = (LENGTH + 31) & ~31u;
  u32 START = aramGetFirstUserAddress();
  PCSampleAllocation **LINK = &pcSamples;
  while (*LINK && (*LINK)->offset - START < LENGTH) {
    START = (*LINK)->offset + (*LINK)->length;
    LINK = &(*LINK)->next;
  }
  const u32 LIMIT = *LINK ? (*LINK)->offset : ARAM_LIMIT;
  if (!ARAM_STORAGE || START > LIMIT || LENGTH > LIMIT - START) {
    return NULL;
  }
  PCSampleAllocation *BLOCK = salMalloc(sizeof(*BLOCK));
  if (!BLOCK) {
    return NULL;
  }
  BLOCK->offset = START;
  BLOCK->length = LENGTH;
  BLOCK->next = *LINK;
  *LINK = BLOCK;
  return ARAM_STORAGE + START;
}

u32 aramGetOffset(const void *BUFFER) {
  return (u32)((const u8 *)BUFFER - ARAM_STORAGE);
}
#endif

void aramUploadData(void* source, size_t destination, u32 length, u32 highPriority,
                    void (*callback)(size_t), MUSY_HOST_USER user) {
#ifdef PORT_AURORA
  ARQRequest REQUEST = {0};
  if (length) {
    ARQPostRequest(&REQUEST, 42, ARQ_TYPE_MRAM_TO_ARAM,
                   highPriority ? ARQ_PRIORITY_HIGH : ARQ_PRIORITY_LOW,
                   (uintptr_t)source, aramGetOffset((const void *)destination), length, NULL);
  }
#else
  (void)highPriority;
  if (length) {
    memmove((void*)destination, source, length);
  }
#endif
  /* Uploads are synchronous. Completion runs after all bytes become visible. */
  if (callback)
    callback(user);
}

void aramSyncTransferQueue(void) {}
void aramInit(unsigned long length) {
#ifdef PORT_AURORA
  u32 CAPACITY = ARGetSize();
  u32 BASE = ARGetBaseAddress();
  ARAM_STORAGE = ARGetStorageAddress();
  ARAM_LIMIT = BASE + MIN(length, CAPACITY > BASE ? CAPACITY - BASE : 0);
#else
  (void)length;
#endif
  pcUploadCallback = NULL;
  pcUploadChunk = 4096;
}
void aramExit(void) {
  for (u32 i = 0; i < HW_MAX_STREAM_BUFFERS; ++i) {
    aramFreeStreamBuffer(i);
  }
  while (pcSamples) {
    PCSampleAllocation* next = pcSamples->next;
    salFree(pcSamples);
    pcSamples = next;
  }
}
unsigned long aramGetZeroBuffer(void) {
#ifdef PORT_AURORA
  return ARGetBaseAddress();
#else
  return 0;
#endif
}
void aramSetUploadCallback(ARAMUploadCallback callback, unsigned long chunkSize) {
  pcUploadCallback = callback;
  pcUploadChunk = chunkSize && chunkSize <= UINT32_MAX - 31 ? (chunkSize + 31) & ~31u : 4096;
}
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
u32 aramGetFirstUserAddress(void) { return aramGetZeroBuffer() + 0x500; }

u32 aramGetUserBytes(u32 totalBytes) { return totalBytes > 0x500 ? totalBytes - 0x500 : 0; }
#endif

#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 2)
u32 aramGetAvailableBytes(ARAMInfo* ai) {
#ifdef PORT_AURORA
  (void)ai;
  u32 START = aramGetFirstUserAddress();
  u32 LARGEST = 0;
  for (PCSampleAllocation *BLOCK = pcSamples; BLOCK; BLOCK = BLOCK->next) {
    LARGEST = MAX(LARGEST, BLOCK->offset - START);
    START = BLOCK->offset + BLOCK->length;
  }
  u32 TAIL = ARAM_LIMIT > START ? ARAM_LIMIT - START : 0;
  return MAX(LARGEST, TAIL);
#else
  return ai->aramTop - ai->aramWrite;
#endif
}
#endif

void* aramStoreData(void* source, unsigned long length
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                    , ARAMInfo* ai
#endif
) {
  if (length > SIZE_MAX - sizeof(PCSampleAllocation) || length > UINT32_MAX)
    return NULL;
#ifdef PORT_AURORA
  void *DEST = allocate_aram((u32)length);
#else
  PCSampleAllocation* result = salMalloc(sizeof(*result) + length);
  void *DEST = result ? result->data : NULL;
  if (result) {
    result->next = pcSamples;
    pcSamples = result;
  }
#endif
  if (!DEST)
    return NULL;
  if (pcUploadCallback) {
    /* The original callback receives a file offset; samples must be NULL at
     * sndPushGroup, so source here is SDIR.offset, never a native pointer. */
    size_t offset = (size_t)source;
    if (offset > UINT32_MAX || length > UINT32_MAX - offset) {
      aramRemoveData(DEST, length
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                     , ai
#endif
      );
      return NULL;
    }
    for (u32 copied = 0; copied < length;) {
      u32 chunk = MIN(pcUploadChunk, length - copied);
      const void* block = pcUploadCallback((u32)offset + copied, chunk);
      if (!block) {
        aramRemoveData(DEST, length
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                     , ai
#endif
      );
        return NULL;
      }
      aramUploadData((void *)block, (size_t)DEST + copied, chunk, 0, NULL, 0);
      copied += chunk;
    }
  } else {
    if (!source && length) {
      aramRemoveData(DEST, length
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                     , ai
#endif
      );
      return NULL;
    }
    aramUploadData(source, (size_t)DEST, (u32)length, 0, NULL, 0);
  }
  return DEST;
}
void aramRemoveData(void* data, unsigned long length
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                    , ARAMInfo* ai
#endif
) {
  (void)length;
  PCSampleAllocation** link = &pcSamples;
  while (*link) {
#ifdef PORT_AURORA
    if (ARAM_STORAGE + (*link)->offset == data) {
#else
    if ((*link)->data == data) {
#endif
      PCSampleAllocation* allocation = *link;
      *link = allocation->next;
      salFree(allocation);
      return;
    }
    link = &(*link)->next;
  }
}
u8 aramAllocateStreamBuffer(u32 length) {
  if (!length)
    return HW_STREAM_BUFFER_INVALID;
  for (u8 i = 0; i < HW_MAX_STREAM_BUFFERS; ++i) {
    if (!pcStreams[i].data) {
#ifdef PORT_AURORA
      pcStreams[i].data = allocate_aram(length);
#else
      pcStreams[i].data = salMalloc(length);
#endif
      if (!pcStreams[i].data)
        return HW_STREAM_BUFFER_INVALID;
      memset(pcStreams[i].data, 0, length);
      pcStreams[i].length = length;
      return i;
    }
  }
  return HW_STREAM_BUFFER_INVALID;
}
size_t aramGetStreamBufferAddress(u8 id, size_t* length) {
  if (length)
    *length = id < HW_MAX_STREAM_BUFFERS ? pcStreams[id].length : 0;
  return id < HW_MAX_STREAM_BUFFERS ? (size_t)pcStreams[id].data : 0;
}
void aramFreeStreamBuffer(u8 id) {
  if (id < HW_MAX_STREAM_BUFFERS && pcStreams[id].data) {
#ifdef PORT_AURORA
    aramRemoveData(pcStreams[id].data, pcStreams[id].length, NULL);
#else
    salFree(pcStreams[id].data);
#endif
    pcStreams[id].data = NULL;
    pcStreams[id].length = 0;
  }
}
#endif
