export module attach_global_exception;
export extern "C++" {
  template<class T> int f(T x) noexcept { return int(x); }
}
