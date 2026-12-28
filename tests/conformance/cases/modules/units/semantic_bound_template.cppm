export module semantic_bound_template;
export template<class X, const X *P> struct Tag {};
export template<class U> using Ptr = Tag<U, nullptr>;
