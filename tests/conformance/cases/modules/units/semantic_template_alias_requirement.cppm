export module semantic_template_alias_requirement;
export template<class T> using Member = typename T::type;
export template<class T> concept Valid = requires {
  typename Member<T>;
};
export template<class T> concept Two = Valid<T> && sizeof(Member<T>) == 2;
export template<class T> constexpr int size() { return sizeof(Member<T>); }
