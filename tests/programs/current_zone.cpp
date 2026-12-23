#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main() {
  const auto *zone = current_zone();
  if (zone != get_tzdb().current_zone())
    return 1;
  std::puts(std::string(zone->name()).c_str());
}
