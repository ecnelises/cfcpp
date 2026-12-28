export module semantic_qualified_outside;
export template<class T> constexpr auto get() { return T::Nested::value; }
