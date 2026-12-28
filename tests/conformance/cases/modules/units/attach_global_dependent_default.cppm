export module attach_global_dependent_default;
export extern "C++" { template<class T, class U = T> struct Both; }
