export module attach_global_function_twice;
export extern "C++" {
  template<class T> int f(T n) { return n; }
}
