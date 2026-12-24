#pragma once
#include "base/base.hpp"
#include <functional>
#include <map>

namespace cf {
// Cancellation must unwind tentative parsing and constant evaluation too.
// Those phases can legitimately catch and discard ordinary source errors.
struct Cancelled {
  string_view stage;
};
using CancelCheck = std::function<bool(string_view)>;
inline void poll(const CancelCheck *check, string_view stage) {
  if (check && (*check)(stage))
    throw Cancelled{stage};
}

// Transient site IDs belong to one compilation. They never borrow a token
// buffer or a compiler object. The physical file survives #line remapping.
class SourceMap {
  struct File {
    string path, bytes;
    vector<size_t> lines;
    Json position(size_t offset) const;
  };
  struct Site {
    unsigned file;
    size_t begin, end;
    unsigned spelling = 0, parent = 0;
  };
  std::map<string, unsigned> ids;
  vector<File> files;
  vector<Site> sites;
  Json span(unsigned id) const;

public:
  unsigned file(const string &path, string_view bytes);
  unsigned token(unsigned file, size_t begin, size_t end);
  unsigned expansion(unsigned call, unsigned spelling);
  void annotate(Json &report) const;
};
} // namespace cf
