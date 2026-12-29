// Client for the optional differential test against a local LLVM checkout.
#include <llvm/Demangle/Demangle.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string_view>

static bool emit(char *text) {
  if (!text)
    return false;
  bool ok = std::puts(text) >= 0;
  std::free(text);
  return ok;
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 1;
  std::string_view mode = argv[1];
  char input[4096];
  while (std::fgets(input, sizeof(input), stdin)) {
    auto n = std::strlen(input);
    if (!n || input[n - 1] != '\n')
      return 2;
    input[--n] = 0;
    if (n && input[n - 1] == '\r')
      input[--n] = 0;
    if (mode == "any") {
      if (std::puts(llvm::demangle(input).c_str()) < 0)
        return 3;
    } else if (mode == "itanium") {
      if (!emit(llvm::itaniumDemangle(input)))
        return 4;
    } else if (mode == "partial") {
      llvm::ItaniumPartialDemangler parser;
      if (parser.partialDemangle(input))
        return 5;
      std::size_t size = 0;
      char *text = parser.finishDemangle(nullptr, &size);
      bool valid = text && size == std::strlen(text) + 1;
      if (!emit(text) || !valid)
        return 6;
    } else if (mode == "microsoft") {
      // Keep invalid examples. Compare the parser's status and consumed
      // length as well as its rendering under a non-default flag set.
      std::size_t read = 0;
      int status = 0;
      char *text = llvm::microsoftDemangle(input, &read, &status,
                                          llvm::MSDF_NoCallingConvention);
      int result = std::printf("%d %zu %s\n", status, read, text ? text : "");
      std::free(text);
      if (result < 0)
        return 7;
    } else {
      return 8;
    }
  }
  return std::ferror(stdin) || std::fflush(stdout) ? 9 : 0;
}
