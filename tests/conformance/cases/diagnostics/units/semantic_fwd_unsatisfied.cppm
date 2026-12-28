export module semantic_fwd_unsatisfied;
export template<class T>
T f(T x)
  requires(sizeof(T) > 4);
