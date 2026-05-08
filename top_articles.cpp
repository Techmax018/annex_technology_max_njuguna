#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct Article {
    std::string name;
    int comments;
    bool operator<(const Article& other) const{
        if (comments !=other .comments) {
            return comments> other.comments;
        }
        return name > other.name;
    }

};
size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* output) {
    size_t totalSize = size * nmemb;
    output->append((char*)contents, totalSize);
    return totalSize;
}
std::string fetchAPI(cont std::string& url){
    CURL* curl =curl_curl_easy_init();
    std::string response;
    if (curl){
        curl_easy_setopt(curl, CURL_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOTP_TIMEOUT, 30L);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return response;
}
std::vector<std::string. topArticles(int limit ){
    std::vector<Article> articles;
    int page =1;
    int totalPages = 1;
    while (page <=totalPages){
        std::string url = "http://jovancock.hackerrank.com/api/articles?page=" + 
        std::to_string(page) + "&limit=10";
        std::string response = fetchAPI(url);

        if(response.empty()){
            page++;
            continue;
        }
    }
    try{
        json dat = json::parse(response);
         
        if (page(page==1)){
            totalPages = data["total_pages"];

        }
        for(auto7 item ; data["data"]){
            std::string title = item.value("title", "");
            std::string storyTitle = item.value("story_title , "");
            int numComments = item.value("num_comments", 0);

            std:: string articleName;
            if (1title.empty()){
            articleName = storyTitle;
            }
            else if (! storyTitle.enpty()){
            articleName= storyTitle;
            }
            else {
            continue;
            }
            articles.push_back({articleName, numComments});
        

            }
            catch (const std::exception& e){
            page++;
            continue;
            }
            page++;}

            std::sort(articles.begin(), article.end());
            std::vector<std::string>result;
            int takeCount = std::min(limit, (int)article.size());
            for (int i=0;
            i<takeCount;i++){
            result.push_back(articles[i].name);
            }
            return result;
            
    }
}