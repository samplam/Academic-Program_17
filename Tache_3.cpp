/* This C++ program requests a list of 466550 words from a website, multiplies it 10 times 
(to have more data to process and a better performance comparison), 
and sorts it in descending order. The program displays the first 1000 sorted words. */

#include <iostream>
#include <vector>
#include <string>
#include <string_view>
#include <algorithm>
#include <chrono>
#include <curl/curl.h>

// Function to store data downloaded by libcurl
size_t ecrire_donnees(void* contenu, size_t taille, size_t nmemb, void* utilisateur) {
    size_t total = taille * nmemb;
    std::string* donnees = static_cast<std::string*>(utilisateur);
    donnees->append(static_cast<char*>(contenu), total);
    return total;
}

int main() {
    std::vector<std::string> mots;
    std::string url = "https://raw.githubusercontent.com/dwyl/english-words/refs/heads/master/words.txt";
    std::string donnees;

    CURL* curl = curl_easy_init();
    if (!curl) {
        std::cerr << "Erreur d'initialisation de libcurl\n";
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, ecrire_donnees);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &donnees);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    auto debut = std::chrono::high_resolution_clock::now(); // Start performance measurement.
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        std::cerr << "Erreur lors du téléchargement : " << res << "\n";
        curl_easy_cleanup(curl);
        return 1;
    }
    curl_easy_cleanup(curl);

    // Split into words
    std::string_view sv(donnees);
    size_t start = 0;
    while (start < sv.size()) {
        size_t end = sv.find_first_of(" \n\r\t", start);
        if (end == std::string_view::npos) end = sv.size();
        if (end > start)
            mots.emplace_back(sv.substr(start, end - start));
        start = end + 1;
    }

    // Create a list of pointers to avoid duplication
    std::vector<std::string*> mots_ptr;
    mots_ptr.reserve(mots.size() * 10);
    for (int i = 0; i < 10; i++)
        for (auto &w : mots)
            mots_ptr.push_back(&w);

    // Descending sort using pointers
    std::sort(mots_ptr.begin(), mots_ptr.end(),
              [](const std::string* a, const std::string* b) { return *a > *b; });

    // Display the first 1000 words
    for (size_t i = 0; i < 1000 && i < mots_ptr.size(); i++)
        std::cout << *(mots_ptr[i]) << "\n";

    std::cout << "La liste précédente contient les 1000 premiers mots triés en ordre décroissant sur un total de "
              << mots_ptr.size() << " words.\n";

    // End performance measurement and display the result.
    auto fin = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duree = fin - debut;
    std::cout << "Temps de traitement : " << duree.count() << " seconds\n";

    return 0;
}