#ifndef B64_HELPER_H
#define B64_HELPER_H

#include <string>
#include <vector>

std::string bin_to_b64(const unsigned char* bin, size_t len);
std::vector<unsigned char> b64_to_bin(const std::string &b64);

#endif
