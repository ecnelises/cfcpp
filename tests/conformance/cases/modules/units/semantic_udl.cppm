export module semantic_udl;

export unsigned long long operator""_scale(unsigned long long n) {
  return n * 3;
}
export unsigned long operator""_len(const char *, unsigned long n) {
  return n;
}
export namespace units {
int operator""_bias(unsigned long long n) { return int(n) + 7; }
} // namespace units
