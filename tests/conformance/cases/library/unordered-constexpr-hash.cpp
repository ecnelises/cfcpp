/* cf-test
purpose = "Support C++26 constexpr std::hash specializations for unordered containers across scalar, string, bitset, vector<bool>, optional, variant, monostate, chrono, and text_encoding keys."
clauses = ["unord.hash", "unord.map", "unord.set"]
years = [26]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
#include <chrono>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <text_encoding>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

enum class Key { A = 1, B = 2 };

constexpr int test_all() {
  std::unordered_map<int, int> mi{{1, 5}, {2, 7}};
  std::unordered_map<Key, int> me{{Key::A, 3}, {Key::B, 4}};
  std::unordered_map<double, int> md{{+0.0, 2}};
  md[-0.0] = 6;
  std::unordered_set<std::nullptr_t> sn{nullptr};

  std::unordered_map<std::string, int> ms{{std::string("ok"), 5}};
  std::unordered_map<std::string_view, int> msv{{"hi", 4}};

  std::unordered_set<std::bitset<8>> sb{std::bitset<8>(0b10101010)};
  std::unordered_set<std::vector<bool>> svb{std::vector<bool>{true, false, true}};

  std::unordered_map<std::optional<int>, int> mo{{std::nullopt, 2}, {7, 3}};
  std::unordered_map<std::variant<int, std::string_view>, int> mv{{1, 1}, {"x", 2}};
  std::unordered_set<std::monostate> sm{std::monostate{}};

  std::unordered_map<std::chrono::seconds, int> mc{{std::chrono::seconds{5}, 1}};
  std::unordered_set<std::chrono::year_month_day> mymd{
      std::chrono::year{2026} / std::chrono::December / std::chrono::day{26}};
  std::unordered_set<std::text_encoding> mte{std::text_encoding::literal()};

  int sum = 0;
  sum += mi.at(1) + mi.at(2);                  // 12
  sum += me.at(Key::A) + me.at(Key::B);        // 7 -> 19
  sum += md.at(+0.0);                          // 6 -> 25
  sum += static_cast<int>(sn.contains(nullptr)); // 1 -> 26
  sum += ms.at(std::string("ok"));             // 5 -> 31
  sum += msv.at("hi");                         // 4 -> 35
  sum += static_cast<int>(sb.contains(std::bitset<8>(0b10101010))); // 1 -> 36
  sum += static_cast<int>(svb.contains(std::vector<bool>{true, false, true})); // 1 -> 37
  sum += mo.at(std::nullopt) + mo.at(7);       // 5 -> 42
  if (mv.at(1) != 1 || mv.at("x") != 2 || !sm.contains(std::monostate{}))
    return 1;
  if (mc.at(std::chrono::seconds{5}) != 1 || mymd.size() != 1 || mte.size() != 1)
    return 2;
  if (md.size() != 1)
    return 3;
  return sum;
}

static_assert(test_all() == 42);

int main() { return test_all(); }
