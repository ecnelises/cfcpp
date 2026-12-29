// The selected Support components are independent of the rest of LLVM.
#include <cstdio>
#include <cstring>
#include <llvm/Support/CRC.h>
#include <llvm/Support/ConvertUTF.h>
#include <llvm/Support/xxhash.h>

static int text() {
  using namespace llvm;
  unsigned count = 0;
  for (UTF32 c = 0; c < 0x110000; ++c) {
    if (c >= 0xd800 && c <= 0xdfff)
      continue;
    UTF8 bytes[4];
    UTF8 *out = bytes;
    const UTF32 *u = &c;
    if (ConvertUTF32toUTF8(&u, &c + 1, &out, bytes + 4, strictConversion) !=
            conversionOK ||
        u != &c + 1)
      return 1;
    unsigned n = 1 + (c >= 128) + (c >= 2048) + (c >= 65536);
    if (out - bytes != n)
      return 2;
    unsigned rest = c;
    for (unsigned i = n - 1; i; --i) {
      if (bytes[i] != (0x80 | (rest & 63)))
        return 3;
      rest >>= 6;
    }
    const unsigned lead[] = {0, 0, 0xc0, 0xe0, 0xf0};
    if (bytes[0] != (lead[n] | rest))
      return 4;

    const UTF8 *src = bytes;
    UTF32 again = 0;
    UTF32 *dst = &again;
    if (ConvertUTF8toUTF32(&src, out, &dst, &again + 1, strictConversion) !=
            conversionOK ||
        src != out || dst != &again + 1 || again != c)
      return 5;

    UTF16 units[2];
    auto *end = units;
    src = bytes;
    if (ConvertUTF8toUTF16(&src, out, &end, units + 2, strictConversion) !=
            conversionOK ||
        src != out || end - units != 1 + (c >= 65536))
      return 6;
    if (c < 65536) {
      if (units[0] != c)
        return 7;
    } else if (units[0] != 0xd800 + ((c - 65536) >> 10) ||
               units[1] != 0xdc00 + (c & 1023))
      return 8;
    const UTF16 *start = units;
    dst = &again;
    again = ~c;
    if (ConvertUTF16toUTF32(&start, end, &dst, &again + 1, strictConversion) !=
            conversionOK ||
        start != end || dst != &again + 1 || again != c)
      return 9;
    ++count;
  }
  return std::printf("%u\n", count) < 0 ? 10 : 0;
}

static int errors() {
  using namespace llvm;
  // Exercise invalid prefixes, truncated sequences and a short output
  // buffer. Compare progress and output to the other compiler's build.
  const UTF8 samples[][5] = {{0x41, 0x80},
                             {0x41, 0xc0, 0x80},
                             {0x41, 0xe2, 0x82},
                             {0x41, 0xed, 0xa0, 0x80},
                             {0x41, 0xf4, 0x90, 0x80, 0x80},
                             {0x41, 0xf0, 0x9f, 0x98, 0x80},
                             {0x41, 0xff},
                             {0x41, 0x42}};
  for (auto &sample : samples)
    for (int n = 1; n <= 5; ++n)
      for (int room = 0; room <= 5; ++room) {
        const UTF8 *src = sample;
        UTF32 buf[5] = {};
        auto *out = buf;
        auto rc = ConvertUTF8toUTF32(&src, sample + n, &out, buf + room,
                                     strictConversion);
        if (out < buf || out > buf + room || src < sample || src > sample + n)
          return 11;
        std::printf("%d %d %d", int(rc), int(src - sample), int(out - buf));
        for (auto *p = buf; p != out; ++p)
          std::printf(" %x", unsigned(*p));
        if (std::putchar('\n') < 0)
          return 12;
      }
  return 0;
}

static int data() {
  // Include empty input and unaligned tails on both sides of the
  // algorithms' size thresholds.
  uint8_t bytes[4104];
  for (unsigned i = 0; i != sizeof(bytes); ++i)
    bytes[i] =
        static_cast<uint8_t>((i * 133u + i * i * 31u + (i >> 5) * 41u) >> 2);
  for (unsigned n = 0; n <= 4096; ++n) {
    llvm::ArrayRef<uint8_t> in(bytes + n % 8, n);
    auto h = llvm::xxh3_128bits(in);
    llvm::JamCRC crc;
    crc.update(in.take_front(n / 3));
    crc.update(in.drop_front(n / 3));
    if (std::printf("%08x %016llx %016llx %016llx %016llx\n", crc.getCRC(),
                    llvm::xxHash64(in), llvm::xxh3_64bits(in), h.low64,
                    h.high64) < 0)
      return 13;
  }
  return 0;
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 14;
  int status = 15;
  if (!std::strcmp(argv[1], "text"))
    status = text();
  if (!std::strcmp(argv[1], "errors"))
    status = errors();
  if (!std::strcmp(argv[1], "data"))
    status = data();
  return std::fflush(stdout) ? 16 : status;
}
