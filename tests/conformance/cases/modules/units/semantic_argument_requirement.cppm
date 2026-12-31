export module semantic_argument_requirement;

export template<class C> constexpr bool accepts_list() {
  return requires(C c) { c({40.5}); };
}
