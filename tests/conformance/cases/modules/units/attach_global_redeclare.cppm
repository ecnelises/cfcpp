export module attach_global_redeclare;
export extern "C++" {
  template<class T> struct A {
    T n;
  };
}
