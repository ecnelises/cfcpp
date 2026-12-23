/* cf-test
purpose = "A stored handle uses the formatter type and output iterator of its context."
clauses = ["format.arg", "format.arg.store", "format.context"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
struct P {
  int value;
};
template <> struct std::formatter<P> {
  constexpr auto parse(std::format_parse_context &p) { return p.begin(); }
  template <class Context> auto format(const P &p, Context &ctx) const {
    auto out = ctx.out();
    *out++ = char(p.value);
    return out;
  }
};
struct Sink {
  using char_type = char;
  template <class T> using formatter_type = std::formatter<T, char>;
  using iterator = char *;
  char *pos;
  char *out() { return pos; }
  void advance_to(char *p) { pos = p; }
};
int main() {
  P p{42};
  auto store = std::make_format_args<Sink>(p);
  std::basic_format_args<Sink> args = store;
  char out[2] = {};
  Sink sink{out};
  std::format_parse_context pc("}");
  std::visit_format_arg(
      [&](auto arg) {
        if constexpr (std::is_same_v<decltype(arg),
                                     std::basic_format_arg<Sink>::handle>)
          arg.format(pc, sink);
      },
      args.get(0));
  return sink.pos == out + 1 ? int(out[0]) : 1;
}
