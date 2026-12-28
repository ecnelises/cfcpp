export module semantic_qualified_directindex;
export template<class... T> constexpr int read() { return T...[1] ::n; }
