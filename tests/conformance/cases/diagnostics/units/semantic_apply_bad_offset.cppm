export module semantic_apply_bad_offset;
export template<int... N>
concept Check = (N + ... + 0) == 6;
export template<int... Ts>
concept Via = Check<1, (Ts + 1)..., 2>;
export template<int... Ts>
  requires Via<Ts...>
int test() {
  return 42;
}
