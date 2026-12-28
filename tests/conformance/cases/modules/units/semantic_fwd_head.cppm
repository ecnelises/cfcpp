export module semantic_fwd_head;
export extern "C++" {
  template<class T>
    requires(sizeof(T) + 1 > 2)
  int f(T);
}
