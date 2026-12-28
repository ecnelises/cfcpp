export module semantic_fwd_unary;
export extern "C++" { template<class T> int f(T) noexcept(!sizeof(T)); }
