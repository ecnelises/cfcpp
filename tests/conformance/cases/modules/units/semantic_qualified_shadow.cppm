export module semantic_qualified_shadow;
namespace provider {
template<class T> struct Data {
  static constexpr int n = sizeof(T);
};
} // namespace provider
export template<class T> constexpr int count() { return provider::Data<T>::n; }
