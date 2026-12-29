// Compare the real LLVM parser, including construction, lookup, destruction
// and error propagation, against the MSVC build of the same library.
#include "llvm/Support/JSON.h"
#include <cstdio>
#include <string>

int main() {
  for (int i = 0; i != 512; ++i) {
    char input[256];
    int n = std::snprintf(
        input, sizeof(input),
        R"({"id":%d,"data":{"flag":%s,"key":"%d-\u00e9\u6c49\ud83d\ude03\n"},"items":[null,%d,1.25e2,"x\u0000y"]})",
        i, i % 2 ? "true" : "false", i, 255 - i);
    if (n < 0 || unsigned(n) >= sizeof(input))
      return 1;
    auto parsed = llvm::json::parse(input);
    if (!parsed) {
      llvm::consumeError(parsed.takeError());
      return 2;
    }
    auto *obj = parsed->getAsObject();
    if (!obj || obj->getInteger("id").value_or(-1) != i || obj->get("wrong"))
      return 3;
    auto *data = obj->getObject("data");
    auto *items = obj->getArray("items");
    if (!data || !items || items->size() != 4 || !(*items)[0].getAsNull())
      return 4;
    auto key = data->getString("key");
    auto flag = data->getBoolean("flag");
    auto tail = (*items)[3].getAsString();
    if (!key || !flag || !tail || tail->size() != 3 || (*tail)[1] != 0)
      return 5;
    auto number = (*items)[1].getAsInteger();
    auto fraction = (*items)[2].getAsNumber();
    if (!number || !fraction || *number != 255 - i || *fraction != 125)
      return 6;
    std::printf("%d %d %d %d ", i, int(*flag), int(*number), int(*fraction));
    for (unsigned char c : *key)
      std::printf("%02x", unsigned(c));
    std::printf("\n");
  }

  for (int depth = 1; depth <= 64; ++depth) {
    std::string input(depth, '[');
    input += "18446744073709551615";
    input.append(depth, ']');
    auto parsed = llvm::json::parse(input);
    if (!parsed) {
      llvm::consumeError(parsed.takeError());
      return 7;
    }
    auto *node = &*parsed;
    for (int i = 0; i < depth; ++i) {
      auto *array = node->getAsArray();
      if (!array || array->size() != 1)
        return 8;
      node = &(*array)[0];
    }
    auto large = node->getAsUINT64();
    if (!large || *large != 18446744073709551615ull || node->getAsInteger())
      return 9;
    std::printf("%d %llu\n", depth, static_cast<unsigned long long>(*large));
  }

  const char *invalid[] = {
      "",       "[",        "{",       "[null,]",   "{\n\"x\" 5}", "null 0",
      "falsex", "1e-",      "\"\\q\"", "\"\\u0a\"", "\"",          "[1 2]",
      "noll",   "\"\xff\"", "true,",   "{\"a\":]"};
  for (auto *input : invalid) {
    auto parsed = llvm::json::parse(input);
    if (parsed)
      return 10;
    auto message = llvm::toString(parsed.takeError());
    if (message.empty())
      return 11;
    std::printf("%s\n", message.c_str());
  }
  return 0;
}
