export module semantic_expand_qualified;
export template<class... T> struct List {};
export template<class... Us> using ConstList = List<Us const...>;
