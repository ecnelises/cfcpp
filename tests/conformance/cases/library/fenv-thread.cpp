/* cf-test
purpose = "Inherit control modes and accumulated exceptions and keep changes local to each thread."
clauses = ["cfenv.syn", "cfenv.thread", "thread.thread.constr"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <cfenv>
#include <thread>
int main() {
  std::fesetenv(FE_DFL_ENV);
  std::fesetround(FE_UPWARD);
  std::feraiseexcept(FE_DIVBYZERO);
  int seen = 0, again = 0;
  std::thread worker([&]() {
    seen = std::fegetround() == FE_UPWARD && std::fetestexcept(FE_DIVBYZERO);
    std::fesetround(FE_DOWNWARD);
    std::feclearexcept(FE_ALL_EXCEPT);
    std::feraiseexcept(FE_INVALID);
    std::jthread nested([&]() {
      again = std::fegetround() == FE_DOWNWARD &&
              std::fetestexcept(FE_ALL_EXCEPT) == FE_INVALID;
      std::fesetenv(FE_DFL_ENV);
    });
    nested.join();
    if (std::fegetround() != FE_DOWNWARD || !std::fetestexcept(FE_INVALID))
      seen = 0;
  });
  worker.join();
  if (!seen || !again)
    return 1;
  return std::fegetround() == FE_UPWARD &&
                 std::fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO
             ? 42
             : 2;
}
