#pragma once

#include "WaterRequest.h"
#include "ResidentialArea.h"
#include "WaterSupply.h"

class RequestManager
{
public:
    // System validation
    static bool validateRequest(
        const WaterRequest& request,
        const ResidentialArea& area,
        double availableWater);

    // Admin approval and water allocation
    static bool reviewRequest(
        WaterRequest& request,
        ResidentialArea& area,
        WaterSupply& supply,
        bool adminApproved);
};