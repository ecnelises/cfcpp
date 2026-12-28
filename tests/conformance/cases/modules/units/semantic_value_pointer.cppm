export module semantic_value_pointer;
export template<class T, const T *P = nullptr>
constexpr bool empty = P == nullptr;
