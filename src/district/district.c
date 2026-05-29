#include "district.h"

district_t* create_district(unsigned int id, const char *name, unsigned int population, int area){
    district_t *district = malloc(sizeof(district_t));
    if (!district) {
        return NULL; // Memory allocation failed
    }
    district->id = id;
    strncpy(district->name, name, sizeof(district->name) - 1);
    district->name[sizeof(district->name) - 1] = '\0';
    district->population = population;
    district->area = area;
    district->density = (float)population / area;
    district->gdp = 0.0f; // Default GDP
    district->unemployment_rate = 0.0f; // Default unemployment rate
    district->max_employment = 0; // Default max employment
    district->tax_rate = 10.0f; // Default tax rate
    // Initialize non-financial attributes with default values
    strncpy(district->mayor, "Unknown", sizeof(district->mayor) - 1);
    district->mayor[sizeof(district->mayor) - 1] = '\0';
    // Assuming the city name is the same as the district name for simplicity
    strncpy(district->city, "Unknown", sizeof(district->city) - 1);
    district->city[sizeof(district->city) - 1] = '\0';
    district->happiness = 0.7f; // Default happiness
    return district;
}

void free_district(district_t *district){
    if (district) {
        free(district);
    }
}

void update_district_attributes(district_t *district){
    if (!district) {
        return; // Invalid district pointer
    }
    // Simulate changes in attributes based on economic and social factors
    district->gdp += (district->population * 1000) * (1 - district->unemployment_rate);
    district->unemployment_rate += 0.01f; // Simulate a slight increase in unemployment
    district->happiness = 1.0f - district->unemployment_rate; // Happiness decreases as unemployment increases
}