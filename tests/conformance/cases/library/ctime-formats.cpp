/* cf-test
purpose = "Expand C locale names, composite formats and alternate modifiers."
clauses = ["ctime.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <ctime>
int main() {
  std::time_t t = 1609459200;
  auto z = std::gmtime(&t);
  char buf[256];
  if (!std::strftime(buf, sizeof buf,
                     "%FT%T %a %b %h %A %B %I%p %x %X %Ec %r %Od %R %% %t%n",
                     z))
    return 1;
  if (std::strcmp(
          buf, "2021-01-01T00:00:00 Fri Jan Jan Friday January 12AM 01/01/21 "
               "00:00:00 Fri Jan  1 00:00:00 2021 12:00:00 AM 01 00:00 % \t\n"))
    return 2;
  return std::strcmp(std::asctime(z), "Fri Jan  1 00:00:00 2021\n") == 0 ? 42
                                                                         : 3;
}
