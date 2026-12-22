#include "base/json.hpp"
#include <charconv>
#include <climits>
#include <stdexcept>

namespace cf {
namespace {
[[noreturn]] void bad(std::string msg) {
    throw std::runtime_error("JSON: " + msg);
}
template <class T> const T& as(const Json& j, const char* type) {
    if (auto p = std::get_if<T>(&j.data)) return *p;
    bad(std::string("expected ") + type);
}

struct Reader {
    std::string_view s;
    size_t p = 0;
    [[noreturn]] void error(std::string msg) const {
        bad("at byte " + std::to_string(p) + ": " + msg);
    }
    void space() {
        while (p < s.size() && (s[p] == ' ' || s[p] == '\t' || s[p] == '\n' || s[p] == '\r'))
            ++p;
    }
    bool take(char c) {
        space();
        if (p == s.size() || s[p] != c) return false;
        ++p;
        return true;
    }
    uint32_t hex4() {
        uint32_t v;
        if (s.size() - p < 4) error("incomplete unicode escape");
        auto r = std::from_chars(s.data() + p, s.data() + p + 4, v, 16);
        if (r.ec != std::errc{} || r.ptr != s.data() + p + 4) error("invalid unicode escape");
        p += 4;
        return v;
    }
    std::string string() {
        if (!take('"')) error("expected string");
        std::string out;
        while (p < s.size()) {
            unsigned char c = s[p++];
            if (c == '"') return out;
            if (c < 32) error("control character in string");
            if (c != '\\') {
                if (c < 128) {
                    out += char(c);
                    continue;
                }
                int n = c >= 0xc2 && c <= 0xdf   ? 1
                        : c >= 0xe0 && c <= 0xef ? 2
                        : c >= 0xf0 && c <= 0xf4 ? 3
                                                 : 0;
                if (!n || s.size() - p < size_t(n)) error("invalid UTF-8");
                uint32_t cp = c & (0x3f >> n);
                for (int i = 0; i < n; i++) {
                    unsigned char d = s[p++];
                    if ((d & 192) != 128) error("invalid UTF-8 continuation");
                    cp = cp * 64 + (d & 63);
                }
                if ((n == 2 && cp < 2048) || (n == 3 && cp < 65536)) error("noncanonical UTF-8");
                out += utf8(cp);
                continue;
            }
            if (p == s.size()) error("missing escape");
            switch (char e = s[p++]) {
            case '"':
            case '\\':
            case '/':
                out += e;
                break;
            case 'b':
                out += '\b';
                break;
            case 'f':
                out += '\f';
                break;
            case 'n':
                out += '\n';
                break;
            case 'r':
                out += '\r';
                break;
            case 't':
                out += '\t';
                break;
            case 'u': {
                uint32_t cp = hex4();
                if (cp >= 0xd800 && cp < 0xdc00) {
                    if (s.substr(p, 2) != "\\u") error("missing low surrogate");
                    p += 2;
                    auto lo = hex4();
                    if (lo < 0xdc00 || lo >= 0xe000) error("invalid low surrogate");
                    cp = 0x10000 + ((cp - 0xd800) << 10) + (lo - 0xdc00);
                }
                out += utf8(cp);
                break;
            }
            default:
                error("invalid escape");
            }
        }
        error("unterminated string");
    }
    Json value(unsigned depth) {
        if (depth > 256) error("nesting limit exceeded");
        if (take('{')) {
            Json::Object obj;
            if (!take('}')) {
                do {
                    auto k = string();
                    if (!take(':')) error("expected ':'");
                    if (!obj.emplace(k, value(depth + 1)).second) error("duplicate key");
                } while (take(','));
                if (!take('}')) error("expected '}'");
            }
            return obj;
        }
        if (take('[')) {
            Json::Array arr;
            if (!take(']')) {
                do {
                    arr.push_back(value(depth + 1));
                } while (take(','));
                if (!take(']')) error("expected ']'");
            }
            return arr;
        }
        if (p == s.size()) error("expected value");
        if (s[p] == '"') return string();
        if (s.substr(p, 4) == "null") {
            p += 4;
            return Json();
        }
        if (s.substr(p, 4) == "true") {
            p += 4;
            return true;
        }
        if (s.substr(p, 5) == "false") {
            p += 5;
            return false;
        }
        size_t n = p + (s[p] == '-');
        if (n + 1 < s.size() && s[n] == '0' && s[n + 1] >= '0' && s[n + 1] <= '9')
            error("leading zero");
        int64_t v;
        auto r = std::from_chars(s.data() + p, s.data() + s.size(), v);
        if (r.ec != std::errc{}) error("expected signed 64-bit integer");
        p = size_t(r.ptr - s.data());
        return v;
    }
};
void write(const Json& j, std::string& out, int level) {
    auto indent = [&](int delta) {
        if (level >= 0) {
            out += '\n';
            out.append(2 * (level + delta), ' ');
        }
    };
    int next = level < 0 ? -1 : level + 1;
    bool first = true;
    auto separator = [&] {
        if (!first) out += ',';
        indent(1);
        first = false;
    };
    switch (j.data.index()) {
    case 0:
        out += "null";
        break;
    case 1:
        out += j.boolean() ? "true" : "false";
        break;
    case 2:
        out += std::to_string(j.number());
        break;
    case 3:
        out += quote(j.str());
        break;
    case 4:
        out += '[';
        for (auto& v : j.array()) {
            separator();
            write(v, out, next);
        }
        if (!first) indent(0);
        out += ']';
        break;
    case 5:
        out += '{';
        for (auto& [k, v] : j.object()) {
            separator();
            out += quote(k);
            out += level < 0 ? ":" : ": ";
            write(v, out, next);
        }
        if (!first) indent(0);
        out += '}';
        break;
    }
}
} // namespace
std::string utf8(uint32_t c) {
    std::string r;
    if (c > 0x10ffff || (c >= 0xd800 && c <= 0xdfff)) bad("invalid unicode scalar");
    if (c < 128)
        r += char(c);
    else {
        if (c >= 0x10000) {
            r += char(0xf0 | (c >> 18));
            r += char(0x80 | ((c >> 12) & 63));
        } else if (c >= 0x800)
            r += char(0xe0 | (c >> 12));
        if (c >= 0x800)
            r += char(0x80 | ((c >> 6) & 63));
        else
            r += char(0xc0 | (c >> 6));
        r += char(0x80 | (c & 63));
    }
    return r;
}
std::string quote(std::string_view s) {
    static constexpr auto hex = "0123456789abcdef";
    std::string r = "\"";
    for (unsigned char c : s) {
        if (c == '"' || c == '\\') {
            r += '\\';
            r += char(c);
        } else if (c < 32) {
            r += "\\u00";
            r += hex[c >> 4];
            r += hex[c & 15];
        } else
            r += char(c);
    }
    r += '"';
    return r;
}
Json Json::parse(std::string_view input) {
    Reader r{input};
    auto v = r.value(0);
    r.space();
    if (r.p != input.size()) r.error("trailing data");
    return v;
}
std::string Json::dump(bool pretty) const {
    std::string out;
    write(*this, out, pretty ? 0 : -1);
    return out;
}
const Json::Array& Json::array() const {
    return as<Array>(*this, "array");
}
const Json::Object& Json::object() const {
    return as<Object>(*this, "object");
}
const std::string& Json::str() const {
    return as<std::string>(*this, "string");
}
int64_t Json::number() const {
    return as<int64_t>(*this, "integer");
}
int Json::integer() const {
    auto n = number();
    if (n < INT_MIN || n > INT_MAX) bad("integer out of range");
    return int(n);
}
bool Json::boolean() const {
    return as<bool>(*this, "boolean");
}
const Json& Json::at(std::string_view k) const {
    auto it = object().find(k);
    if (it == object().end()) bad("missing '" + std::string(k) + "'");
    return it->second;
}
const Json& Json::get(std::string_view k) const {
    static const Json none;
    auto it = object().find(k);
    return it == object().end() ? none : it->second;
}
Json& Json::operator[](std::string k) {
    if (null()) data = Object{};
    if (!std::holds_alternative<Object>(data)) bad("expected object");
    return std::get<Object>(data)[std::move(k)];
}
} // namespace cf
