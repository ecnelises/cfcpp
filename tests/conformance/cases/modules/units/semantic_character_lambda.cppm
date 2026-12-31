export module semantic_character_lambda;

export template<class T> constexpr int transform(T x) {
  using Result = decltype(x);
  auto call = [](char c) {
    Result local{1234};
    return local - 1192 + c - 'a';
  };
  return call('a');
}
export template<class T> constexpr int sizes(T x) {
  auto width = []<class U>(U) { return int(sizeof(U)); };
  return x + width(u'Z') + width(U'Z');
}
