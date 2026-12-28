export module attach_global_argument;
export extern "C++" {
  template<class T> int f(T n, int x = 2) { return int(n) + x; }
}
