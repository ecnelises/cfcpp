/* cf-test
purpose = "Concatenate move-only values without copying them"
clauses = ["exec.when.all"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
struct Token {
  int n;
  Token(int n) : n(n) {}
  Token(const Token &) = delete;
  Token(Token &&) noexcept = default;
};
int main() {
  auto s = when_all(just(Token{40}), just(Token{2}));
  auto [a, b] = *std::this_thread::sync_wait(std::move(s));
  return a.n + b.n;
}
