export module semantic_fwd_handler;
export extern "C++" { template<class T> int f(T) noexcept(sizeof(T) > 1); }
