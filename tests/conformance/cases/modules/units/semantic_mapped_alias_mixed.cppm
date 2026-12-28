export module semantic_mapped_alias_mixed;
export template<class A>
concept S = sizeof(A) > 0;
export template<class, int N> struct X {};
export template<class T, class U> using Y = X<T, sizeof(U)>;
