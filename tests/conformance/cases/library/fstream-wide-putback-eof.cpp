/* cf-test
purpose = "Putback after probing EOF recovers the start of the last complete multibyte input character."
clauses = ["filebuf.virtuals", "streambuf.pub.pback"]
mode = "run"
result = 42
hosted = true
profile = "wide-utf8"
*/
#include <fstream>
int main() {
  {
    std::wofstream out("file", std::ios::binary);
    out << L"é海";
  }
  std::wfilebuf in;
  if (!in.open("file", std::ios::in | std::ios::binary) ||
      in.sbumpc() != L'é' || in.sbumpc() != L'海')
    return 1;
  if (in.sgetc() != std::char_traits<wchar_t>::eof() || in.sungetc() != L'海')
    return 2;
  auto start = in.pubseekoff(0, std::ios::cur, std::ios::in);
  if (start != std::wstreampos(2) || in.pubsync() != 0)
    return 3;
  return in.sbumpc() == L'海' ? 42 : 4;
}
