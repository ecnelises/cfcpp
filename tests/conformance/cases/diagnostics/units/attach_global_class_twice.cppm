export module attach_global_class_twice;
export extern "C++" {
  template<class T> struct A {
    T x;
  };
}
