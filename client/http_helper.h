#ifndef HTTP_HELPER_H
#define HTTP_HELPER_H

#include <string>

std::string http_post_json(const std::string &url, const std::string &json_body);

#endif
