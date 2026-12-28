export module semantic_fwd_overload;
export extern "C++" {
  template<class T> int value(T);
  template<class T> int value(T *);
}
