export module semantic_instantiated_constrain;
export template<class T>
  requires(sizeof(T) > 1)
int add(T n) {
  return n + n;
}
template int add<int>(int);
