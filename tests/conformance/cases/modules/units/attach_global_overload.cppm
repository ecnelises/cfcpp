export module attach_global_overload;
export extern "C++" {
  template<class T> int size(T n) { return n; }
}
