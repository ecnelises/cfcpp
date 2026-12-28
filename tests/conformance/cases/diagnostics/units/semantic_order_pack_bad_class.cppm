export module semantic_order_pack_bad_class;
export template<class T> struct Box {};
export template<class... Us>
concept Many = sizeof...(Us) > 0;
export template<class... Ts>
concept Via = Many<Box<Ts>...>;
export template<class T>
  requires Many<Box<int>, Box<short>>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<int, char> && true)
int choose(T value_arg) {
  return 42;
}
