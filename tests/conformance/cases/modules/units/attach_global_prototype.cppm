export module attach_global_prototype;
export extern "C++" {
  template<class T> int f(T n) { return int(n); }
}
