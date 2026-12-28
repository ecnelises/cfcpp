export module semantic_fwd_dependent_default;
export extern "C++" { template<class T> int f(T n, int m = sizeof(T)); }
