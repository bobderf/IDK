#ifndef COUNTRY_H
#define COUNTRY_H

#define MAX_DISTRICTS 100

#include "../district/district.h"

// A strucutre to represent a country, which contains multiple districts.
typedef struct {
    char name[256];
    char capital[256];
    district_t *districts[MAX_DISTRICTS];
    int num_districts;
} country_t;

// Function to add a district to a country and return the count of districts.
int add_district(country_t *country, district_t *district);

#endif // COUNTRY_H