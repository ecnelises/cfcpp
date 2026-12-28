export module semantic_concept_identity;
export template<class T> concept Sized = sizeof(T) > 0;
export namespace inner {
template<class T, class U = T *, class V = U **> struct Box { T value; };
template<class T> using Alias = Box<T>;
template<class T> concept Good = Sized<Alias<T>>;
}
export template<class T> requires inner::Good<T>
constexpr int evaluate(T) { return 1; }
export template<class T> requires (Sized<inner::Box<T, T *, T ***>> && sizeof(T) > 0)
constexpr int evaluate(T) { return 42; }
