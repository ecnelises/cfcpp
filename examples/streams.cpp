// Read a quoted label and the signed entries that follow it.
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>
#include <string>
#include <syncstream>

struct Thousands : std::numpunct<char> {
  char do_thousands_sep() const override { return ','; }
  std::string do_grouping() const override { return "\3"; }
};

int main() {
  const std::locale display(std::locale::classic(), new Thousands);
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream row(line);
    std::string label;
    if (!(row >> std::quoted(label)))
      return 1;
    long long sum = 0;
    while (row >> std::ws && !row.eof()) {
      int entry = 0;
      if (!(row >> entry))
        return 2;
      using Limits = std::numeric_limits<long long>;
      if ((entry > 0 && sum > Limits::max() - entry) ||
          (entry < 0 && sum < Limits::min() - entry))
        return 3;
      sum += entry;
    }
    std::osyncstream out(std::cout);
    out.imbue(display);
    out << std::quoted(label) << " = " << sum << '\n';
  }
  return std::cin.bad() ? 4 : 0;
}
