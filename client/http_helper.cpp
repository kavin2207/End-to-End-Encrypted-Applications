#include "http_helper.h"
#include <curl/curl.h>
#include <string>

static size_t write_callback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

std::string http_post_json(const std::string &url, const std::string &json_body) {
    CURL* curl = curl_easy_init();
    std::string response;
    if (!curl) return "";

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_body.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode res = curl_easy_perform(curl);
    (void)res; // ignore for minimal example; you may check res

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return response;
}
