// Corner Call engine: plans a straight (unfolded) path whose Nth bounce is a corner.
#define API(n) extern "C" __attribute__((export_name(#n)))
static double Lx, Ly, px, py, dx, dy, len, dist, X, Y;
static int N, hits;
static unsigned seed = 1;
static double rnd() { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed / 4294967296.0; }
static double fl(double v) { return __builtin_floor(v); }
// Mirror an unfolded coordinate back into [0, L]
static double fold(double u, double L) { double m = u - 2 * L * fl(u / (2 * L)); return m <= L ? m : 2 * L - m; }
// Does any earlier wall hit also land in a corner?
static bool early(int a, double x, double y, double ex, double ey) {
  for (int i = 1; i < a; i++) {
    double v = y + (i * Lx - x) / ex * ey, r = v / Ly;
    if (__builtin_fabs(r - fl(r + .5)) * Ly < 1.5) return true;
  }
  return false;
}
API(plan) void plan(double w, double h, int n, unsigned s) {
  Lx = w; Ly = h; N = n; seed = s | 1; dist = 0; hits = 0;
  double best = 1e18;
  for (int t = 0; t < 400; t++) {
    double x = (.05 + .9 * rnd()) * Lx, y = (.05 + .9 * rnd()) * Ly;
    int mid = 1 + (int)((N - 1) * Ly / (Lx + Ly) + rnd() * 3);
    int a = mid < 1 ? 1 : mid > N ? N : mid, b = N + 1 - a; // a + b - 1 == N bounces
    double ex = a * Lx - x, ey = b * Ly - y;
    double score = ex > ey ? ex / ey : ey / ex;            // 1 == a natural 45 degrees
    if (early(a, x, y, ex, ey)) score += 100;
    if (score < best) { best = score; px = x; py = y; dx = ex; dy = ey; }
  }
  len = __builtin_sqrt(dx * dx + dy * dy);
}
static int flip;
API(mirror) void mirror(int f) { flip = f; }
API(step) int step(double d) {
  dist += d; if (dist > len) dist = len;
  double k = dist / len, u = px + dx * k, v = py + dy * k;
  X = fold(u, Lx); Y = fold(v, Ly);
  if (flip & 1) X = Lx - X;
  if (flip & 2) Y = Ly - Y;
  if (dist >= len) hits = N;
  else { hits = (int)(fl(u / Lx) + fl(v / Ly)); if (hits > N - 1) hits = N - 1; }
  return hits;
}
API(x) double gx() { return X; }
API(y) double gy() { return Y; }
API(left) double left() { return len - dist; }
