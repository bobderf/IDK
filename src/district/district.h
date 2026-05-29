#ifndef DISTRICT_H
#define DISTRICT_H

#include <stdio.h>
#include <stdlib.h>

// A structure to represent a section of a country and population, economy, and other attributes.
typedef struct {
    unsigned int id;
    char name[256];
    unsigned int population;
    int area;
    float density;
    float gdp;
    float unemployment_rate;
    int max_employment;
    float tax_rate;
    // Non financial attributes
    char mayor[256];
    char city[256];
    float happiness;
}district_t;

// Function to create a new district with the given attributes and return a pointer to it.
district_t* create_district(unsigned int id, const char *name, unsigned int population, int area);

// Function to free the memory allocated for a district.
void free_district(district_t *district);

// Update the changing attributes of a district based on economic and social factors.
void update_district_attributes(district_t *district);

#endif // DISTRICT_H