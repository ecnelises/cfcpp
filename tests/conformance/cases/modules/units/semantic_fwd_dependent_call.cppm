export module semantic_fwd_dependent_call;
export extern "C++" {
  template<class T> int f(T);
  template<class U> int g(U x) { return f(x); }
}
