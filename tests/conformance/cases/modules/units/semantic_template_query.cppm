export module semantic_template_query;
export template<class T, int N> struct Block {
  T data[N];
};
export template<class T> using Four = Block<T, 4>;
export template<class T> concept Correct =
    alignof(const Four<T>) == alignof(T) &&
    sizeof(Block<T, 2 + 2>) == sizeof(T) * 4;
export template<class T> constexpr int size() {
  return sizeof(Block<Four<T>, 3>);
}
