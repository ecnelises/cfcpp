#pragma once
#include <ctime>
using std::asctime;
using std::clock;
using std::clock_t;
using std::ctime;
using std::difftime;
using std::gmtime;
using std::localtime;
using std::mktime;
using std::size_t;
using std::strftime;
using std::time;
using std::time_t;
using std::timespec;
using std::timespec_get;
using std::tm;
#if __cplusplus >= 202603L
using std::gmtime_r;
using std::localtime_r;
using std::timegm;
using std::timespec_getres;
#endif
