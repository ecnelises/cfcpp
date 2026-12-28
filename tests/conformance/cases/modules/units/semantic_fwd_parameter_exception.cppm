export module semantic_fwd_parameter_exception;
export extern "C++" { template<class T> int f(T n) noexcept(sizeof(n) > 1); }
