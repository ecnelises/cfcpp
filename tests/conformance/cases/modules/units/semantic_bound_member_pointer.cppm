export module semantic_bound_member_pointer;
export template<class U, const typename U::type *P> constexpr int x = *P;
