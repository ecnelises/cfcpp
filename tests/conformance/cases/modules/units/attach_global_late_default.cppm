export module attach_global_late_default;
export extern "C++" {
  template<class T> struct A {
    T x;
  };
}
