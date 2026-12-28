export module semantic_fwd_condition;
export extern "C++" { template<class T> int f(T) noexcept(sizeof(T) > 1); }
