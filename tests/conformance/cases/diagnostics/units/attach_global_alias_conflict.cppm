export module attach_global_alias_conflict;
export extern "C++" { template<class T> using X = T; }
