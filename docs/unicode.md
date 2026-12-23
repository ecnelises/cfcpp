# Character Sets and Identifiers

cfcpp decodes source files as UTF-8, skips the UTF-8 BOM at the beginning of the file, and normalizes CR and CRLF to line feeds. Byte sequence corruption, overlong encodings, surrogate code points, and values exceeding U+10FFFF trigger diagnostics. Line and column numbers in source locations start from 1, with column numbers calculated based on Unicode scalar values. A tab character occupies one column, and combining characters each occupy one column. The content within raw strings is restored to its state before physical line splicing.

## Identifiers

- C++20 distinguishes between leading and subsequent characters according to the lex.name tables 2 and 3 in [N4861](https://timsong-cpp.github.io/cppwp/n4861/lex.name). This pattern permits some characters that are excluded by later standards.
- C++23 and C++26 use XID_Start, XID_Continue, and the underscore according to [N4950](https://timsong-cpp.github.io/cppwp/n4950/lex.name) and [N5050](https://timsong-cpp.github.io/cppwp/n5050/lex.name), respectively. Both versions share the [Unicode 15.1](https://www.unicode.org/versions/Unicode15.1.0/) data, with the version basis being the normative reference in [N5050](https://timsong-cpp.github.io/cppwp/n5050/intro.refs).
- Check NFC after replacing universal character names. The algorithm performs canonical decomposition, stably orders combining marks, and then applies blocking and exclusion rules for composition. Hangul syllables are processed according to the code point formula. If the result differs, report `E.lex.identifier.nfc` without automatically rewriting the identifier. String and character literals retain the specified character sequence.
- Starting with C++23, [named universal character names](https://timsong-cpp.github.io/cppwp/n4950/lex.charset) are supported. The name must match exactly, including case, spaces, and the number of hexadecimal digits in the suffix. Aliases in the control, correction, and alternate categories are permitted. For example, `U'\N{LINE FEED}'` is legal, while the abbreviation `U'\N{LF}'` is not.

## Literals and implementation selection

Ordinary strings and UTF-8 strings use UTF-8. Wide strings use UTF-16 on Windows targets and UTF-32 on all other existing targets. Numeric escapes directly specify a single encoding unit. The common encoding prefix of adjacent strings is determined before checking the range of escapes. Since C++23, `u8` strings can initialize `char` or `unsigned char` arrays, as specified in [dcl.init.string](https://timsong-cpp.github.io/cppwp/n4950/dcl.init.string). C++20 is judged according to the selected N4861 text.

Ordinary multicharacter constants accept two to four characters that can each be encoded in a single byte, have type `int`, and place the bytes from high to low in source order, for example the value of `'AB'` is `0x4142`. C++20 and C++23 apply this rule to a single character that exceeds the ordinary single-byte encoding range by using its UTF-8 byte sequence. C++26 diagnoses such single-character constants as ill-formed per [N5050 lex.ccon](https://timsong-cpp.github.io/cppwp/n5050/lex.ccon). Wide multicharacter constants in C++20 take the last character, using a question mark for characters that exceed the wide character encoding unit. Conditional preprocessing and expression evaluation share the same character constant decoding entry point.

## Data, Licensing, and Revalidation

[Generate scripts](../scripts/unicode_data.py) pin the SHA-256 checksum of the official UCD.zip, and the generated interval, decomposition, composition, and name tables are committed with the source code. The license is available at [Unicode License v3](../licenses/Unicode.txt). Neither normal compilation nor execution requires network access.

~~~sh
make unicode UCD_ARCHIVE=/path/to/UCD.zip
~~~

When `UCD_ARCHIVE` is omitted, a fixed version is downloaded from the official Unicode site. When upgrading the data version, the tables can be regenerated using `python3 scripts/unicode_data.py --archive /path/to/UCD.zip`. The tests first verify that the tables can be reconstructed byte-for-byte, then compare the results of the [standalone test program](../tests/unicode.cpp) against official character properties, character names, aliases, and NormalizationTest.txt. Identifier properties and single-character NFC are verified for all non-surrogate scalar values, while sequences are verified according to the five-column requirements of UAX #15. [clause cases](../tests/conformance/cases) with the `unicode-` prefix are separately validated for source programs, error numbers, diagnostic locations, and execution results.
