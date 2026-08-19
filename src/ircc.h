#ifndef IRCC_H_
#define IRCC_H_

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#include <string>
#include <utility>
#include <vector>
extern std::string ircc_string(const std::string &key);
extern std::vector<uint8_t> ircc_vector(const std::string &key);
extern std::pair<const char *, size_t> ircc_pair(const std::string &key);
extern std::vector<std::string> ircc_keys();
extern "C" const char *ircc_c_string(const char *key, size_t *sizeptr);
extern "C" const char *ircc_name_by_no(size_t no);
#else
extern const char *ircc_c_string(const char *key, size_t *sizeptr);
extern const char *ircc_name_by_no(size_t no);
#endif

#endif
