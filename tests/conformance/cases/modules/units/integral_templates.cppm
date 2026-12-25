export module integral_templates;
export namespace itpl {
template <class T, unsigned N, bool Extra = (N > 2u)> struct Block {
  T data[N + Extra];
};
template <class T, unsigned long N, long long M = 2LL>
using Matrix = T[N + M];
template <class T, unsigned N, bool Wide = !false && (N >= 0x1eU)>
struct Frame {
  T bytes[N + 12u * Wide];
};
template <class T, bool Enabled = true, unsigned Pad = 1u> struct Flags {
  T data[Pad + Enabled + !false];
};
} // namespace itpl
