export module semantic_concept_result;

export namespace api {
template<class T> concept Four = sizeof(T) == 4;
template<class T, template<class> concept C> concept Apply = C<T>;
}
export template<class T, template<class> concept P> concept Check = requires(T t) {
  { t.read() } -> P;
};
export template<class T, template<class> concept Q> concept Forward = requires(T t) {
  { t.read() } -> api::Apply<Q>;
};
export template<class T> concept Narrow = requires(T t) {
  { t.read() } -> api::Apply<api::Four>;
};
