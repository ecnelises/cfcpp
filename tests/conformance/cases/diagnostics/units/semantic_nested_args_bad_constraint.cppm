export module semantic_nested_args_bad_constraint;
export template<class... U> struct List {};
export template<class... T>
int f(List<T...>)
  requires(sizeof...(T) == 2)
{
  return 36 + (sizeof(T) + ... + 0);
}
