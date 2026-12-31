export module semantic_value_bridge;
export import semantic_value_id;

export template<class T> constexpr int via_bridge() {
  return doubled<T> + width<T *, 5>;
}
