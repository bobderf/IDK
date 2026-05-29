#include "country.h"

// Function to add a district to a country and return the count of districts.
int add_district(country_t *country, district_t *district){
    if (country->num_districts >= MAX_DISTRICTS) {
        return -1; // Maximum number of districts reached
    }
    country->districts[country->num_districts] = district;
    country->num_districts++;
    return country->num_districts;
}