export module attach_cross_globfn;
export extern "C++" {
  int inc(int n) { return n + 1; }
}
