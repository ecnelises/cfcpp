#include "front/unicode.hpp"
#include <algorithm>
#include <charconv>
#include <utility>
#include <vector>

namespace cf::front::unicode {
namespace {
struct Interval {
  uint32_t first, last;
};
struct CombiningRange {
  uint32_t first, last;
  uint8_t order;
};
struct Mapping {
  uint32_t first, second, result;
};
struct NameRange {
  uint32_t first, last;
  std::string_view prefix;
};
struct NameIndex {
  uint32_t offset, scalar;
};
#include "front/unicode_data.inc"
#include "front/unicode_names.inc"

// [lex.name] N4861 tables 2 and 3. Supplementary planes have the
// same end exclusions and are handled arithmetically.
constexpr Interval legacy[] = {
    {0x00a8, 0x00a8}, {0x00aa, 0x00aa}, {0x00ad, 0x00ad}, {0x00af, 0x00af},
    {0x00b2, 0x00b5}, {0x00b7, 0x00ba}, {0x00bc, 0x00be}, {0x00c0, 0x00d6},
    {0x00d8, 0x00f6}, {0x00f8, 0x167f}, {0x1681, 0x180d}, {0x180f, 0x1fff},
    {0x200b, 0x200d}, {0x202a, 0x202e}, {0x203f, 0x2040}, {0x2054, 0x2054},
    {0x2060, 0x206f}, {0x2070, 0x218f}, {0x2460, 0x24ff}, {0x2776, 0x2793},
    {0x2c00, 0x2dff}, {0x2e80, 0x2fff}, {0x3004, 0x3007}, {0x3021, 0x302f},
    {0x3031, 0xd7ff}, {0xf900, 0xfd3d}, {0xfd40, 0xfdcf}, {0xfdf0, 0xfe44},
    {0xfe47, 0xfffd}};
constexpr Interval legacy_combining[] = {
    {0x300, 0x36f}, {0x1dc0, 0x1dff}, {0x20d0, 0x20ff}, {0xfe20, 0xfe2f}};

bool contains(std::span<const Interval> ranges, uint32_t cp) {
  auto it = std::ranges::lower_bound(ranges, cp, {}, &Interval::last);
  return it != ranges.end() && cp >= it->first;
}

uint8_t combining_class(uint32_t cp) {
  if (cp < 0x300)
    return 0;
  auto it = std::ranges::lower_bound(combining_classes, cp, {},
                                     &CombiningRange::last);
  return it != std::end(combining_classes) && cp >= it->first ? it->order : 0;
}

// Unicode 15.1, sections 3.11 and 3.12. Hangul decomposition and
// composition are algorithmic and do not appear in UnicodeData.txt.
constexpr uint32_t syllable_base = 0xac00, leading_base = 0x1100,
                   vowel_base = 0x1161, trailing_base = 0x11a7;
constexpr uint32_t leading_count = 19, vowel_count = 21, trailing_count = 28;
constexpr uint32_t block_size = vowel_count * trailing_count;
constexpr uint32_t syllable_count = leading_count * block_size;

struct Scalar {
  uint32_t value;
  uint8_t order;
};
void decompose(uint32_t cp, std::vector<Scalar> &out) {
  if (cp - syllable_base < syllable_count) {
    auto index = cp - syllable_base;
    out.push_back({leading_base + index / block_size, 0});
    out.push_back({vowel_base + index % block_size / trailing_count, 0});
    if (index % trailing_count)
      out.push_back({trailing_base + index % trailing_count, 0});
    return;
  }
  auto it = std::ranges::lower_bound(decompositions, cp, {}, &Mapping::first);
  if (it != std::end(decompositions) && it->first == cp) {
    decompose(it->second, out);
    if (it->result)
      decompose(it->result, out);
    return;
  }
  out.push_back({cp, combining_class(cp)});
}
uint32_t compose(uint32_t starter, uint32_t next) {
  if (starter - leading_base < leading_count && next - vowel_base < vowel_count)
    return syllable_base + (starter - leading_base) * block_size +
           (next - vowel_base) * trailing_count;
  if (starter - syllable_base < syllable_count &&
      (starter - syllable_base) % trailing_count == 0 && next > trailing_base &&
      next - trailing_base < trailing_count)
    return starter + next - trailing_base;
  auto it = std::ranges::lower_bound(
      compositions, std::pair(starter, next), {},
      [](const Mapping &m) { return std::pair(m.first, m.second); });
  if (it != std::end(compositions) && it->first == starter &&
      it->second == next)
    return it->result;
  return 0;
}

std::string_view name_of(const NameIndex &entry) {
  constexpr auto block = sizeof(name_text[0]);
  return name_text[entry.offset / block] + entry.offset % block;
}
} // namespace

bool identifier(uint32_t cp, bool initial, int year) {
  if (cp < 128)
    return cp == '_' || (cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z') ||
           (!initial && cp >= '0' && cp <= '9');
  if (year >= 23)
    return initial ? contains(xid_start, cp) : contains(xid_continue, cp);
  if (cp > 0xffff)
    return cp <= 0xefffd && (cp & 0xffff) <= 0xfffd;
  return contains(legacy, cp) && !(initial && contains(legacy_combining, cp));
}

bool normalized(std::span<const uint32_t> text) {
  if (std::ranges::all_of(text, [](uint32_t cp) { return cp < 0x300; }))
    return true;
  std::vector<Scalar> buffer;
  buffer.reserve(text.size());
  for (auto cp : text)
    decompose(cp, buffer);

  // Stable canonical ordering of each non-starter run. Sorting whole
  // runs also bounds work for long sequences in untrusted source text.
  for (auto it = buffer.begin(); it != buffer.end();) {
    if (!it->order) {
      ++it;
      continue;
    }
    auto last =
        std::find_if(it + 1, buffer.end(), [](auto s) { return !s.order; });
    if (last - it > 1)
      std::stable_sort(it, last,
                       [](auto a, auto b) { return a.order < b.order; });
    it = last;
  }

  // Recompose in place. A surviving mark of equal or higher combining
  // class blocks a later composition with the last starter.
  Scalar *starter = nullptr;
  uint8_t previous = 0;
  size_t count = 0;
  for (auto item : buffer) {
    if (starter && (!previous || previous < item.order)) {
      if (auto combined = compose(starter->value, item.value)) {
        starter->value = combined;
        continue;
      }
    }
    if (!item.order)
      starter = &buffer[count];
    buffer[count++] = item;
    previous = item.order;
  }
  return count == text.size() &&
         std::ranges::equal(text, std::span(buffer).first(count), {},
                            std::identity{}, &Scalar::value);
}

std::optional<uint32_t> named_character(std::string_view name) {
  // [lex.universal.char] requires exact names, including spaces and case.
  auto it = std::ranges::lower_bound(name_index, name, {}, name_of);
  if (it != std::end(name_index) && name_of(*it) == name)
    return it->scalar;
  for (auto &range : name_ranges) {
    if (!name.starts_with(range.prefix))
      continue;
    auto suffix = name.substr(range.prefix.size());
    if (suffix.size() < 4 || suffix.size() > 6 ||
        (suffix.size() > 4 && suffix.front() == '0') ||
        suffix.find_first_of("abcdef") != suffix.npos)
      return {};
    uint32_t cp = 0;
    auto end = suffix.data() + suffix.size();
    auto parsed = std::from_chars(suffix.data(), end, cp, 16);
    if (parsed.ec != std::errc{} || parsed.ptr != end)
      return {};
    if (cp >= range.first && cp <= range.last)
      return cp;
  }
  return {};
}
} // namespace cf::front::unicode
