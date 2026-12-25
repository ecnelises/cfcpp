#include <nlohmann/json.hpp>
int main() {
  nlohmann::json item = {{"answer", 42}};
  return item.at("answer").get<int>() == 42 ? 0 : 1;
}
