export module attach_global_pack;
export extern "C++" {
  template<class... Ts> int count(Ts... x) { return (x + ... + 0); }
}
