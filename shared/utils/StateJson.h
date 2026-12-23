#pragma once
#include "../../shared/utils/AppState.hpp"
#include "../track/map.h"

void fromJson(JsonDocument& doc);
void toJson(JsonDocument& doc);



void toCondensedJson(JsonDocument& doc);
void fromCondensedJson(JsonDocument& doc);

bool hasStateChanged();
