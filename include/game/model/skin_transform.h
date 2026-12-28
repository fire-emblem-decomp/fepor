// the 3x4 transform the skin routines pass in f0 to f7. SkinBlendMatrices leaves it there and SkinMoveVertices and SkinMoveNormals read it
// from there, with no argument naming them. each f register holds two floats (ps0 and ps1), the four columns of the
// matrix are (f0, f1), (f2, f3), (f4, f5) and (f6, f7). a column holds its three rows in ps0 and ps1 of the first register
// and ps0 of the second, f6 and f7 are the translation.
// the ps1 of f1, f3, f5 and f7 carry whatever f7 held when SkinBlendMatrices started. the host passes the record instead
#ifndef GAME_SKIN_TRANSFORM_H
#define GAME_SKIN_TRANSFORM_H
typedef struct Xform8006D9E4 {
  f32 F[8][2];
} Xform8006D9E4;

#ifndef __MWERKS__
// one record of two s16 triplets, read and written through gqr6. the first triplet moves by the translation column when T
// is set, the second never does (the asm does a multiply for it where the first does a multiply add). the records are
// skin vertex blocks of a .gs model, which stay big-endian for gx, so each s16 is read and written big-endian
static inline void xform_rec(const Xform8006D9E4 *X, const u8 *S, u8 *D, int T) {
  f32 V[6];
  f32 R[6];
  int K;

  for (K = 0; K < 6; K++) {
    s16 IN = (s16)port_get_be16(S + K * 2);
    V[K] = port_psq_l1(&IN, 6);
  }
  for (K = 0; K < 2; K++) {
    f32 L0;
    f32 L1;
    f32 L2;
    f32 XV = V[K * 3];
    f32 YV = V[K * 3 + 1];
    f32 ZV = V[K * 3 + 2];

    if (K == 0 && T) {
      L0 = port_fmaf(X->F[0][0], XV, X->F[6][0]);
      L1 = port_fmaf(X->F[0][1], XV, X->F[6][1]);
      L2 = port_fmaf(X->F[1][0], XV, X->F[7][0]);
    } else {
      L0 = X->F[0][0] * XV;
      L1 = X->F[0][1] * XV;
      L2 = X->F[1][0] * XV;
    }
    L0 = port_fmaf(X->F[2][0], YV, L0);
    L1 = port_fmaf(X->F[2][1], YV, L1);
    L2 = port_fmaf(X->F[3][0], YV, L2);
    L0 = port_fmaf(X->F[4][0], ZV, L0);
    L1 = port_fmaf(X->F[4][1], ZV, L1);
    L2 = port_fmaf(X->F[5][0], ZV, L2);
    R[K * 3] = L0;
    R[K * 3 + 1] = L1;
    R[K * 3 + 2] = L2;
  }
  for (K = 0; K < 6; K++) {
    s16 OUT = (s16)port_psq_st1(R[K], 6);
    port_put_be16(D + K * 2, (u16)OUT);
  }
}
#endif
#endif
