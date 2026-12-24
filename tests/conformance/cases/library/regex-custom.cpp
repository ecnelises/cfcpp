/* cf-test
purpose = "Consult user translation and collation hooks, including a two-character collating element."
clauses = ["re.req", "re.grammar"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
struct Fold : std::regex_traits<char> {
  char translate(char c) const { return c == '4' ? 'a' : c; }
  char translate_nocase(char c) const {
    return c == '!' ? 'a' : std::regex_traits<char>::translate_nocase(c);
  }
  template <class I> std::string transform_primary(I first, I last) const {
    std::string key;
    for (; first != last; ++first)
      key.push_back(translate_nocase(*first));
    return key;
  }
  template <class I> std::string lookup_collatename(I first, I last) const {
    std::string name(first, last);
    if (name == "digraph")
      return "ch";
    return std::regex_traits<char>::lookup_collatename(first, last);
  }
};
int main() {
  using E = std::basic_regex<char, Fold>;
  E pair("a[a-b]", E::collate);
  if (!std::regex_match("44", pair))
    return 1;
  pair.assign("[[=a=]]+");
  if (!std::regex_match("aA!", pair))
    return 2;
  pair.assign("[[.digraph.]]{2,3}");
  if (!std::regex_match("chch", pair) || std::regex_match("ch", pair))
    return 3;
  pair.assign("a[abc]A", E::icase);
  if (!std::regex_match("!!!", pair))
    return 4;
  return 42;
}
