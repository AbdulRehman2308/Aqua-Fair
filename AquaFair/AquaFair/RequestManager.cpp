
#include "RequestManager.h"

// System Validation
bool RequestManager::validateRequest(
    const WaterRequest& request,
    const ResidentialArea& area,
    double availableWater)
{
    if (request.getAreaId() != area.getId())
        return false;

    if (request.getRequestedAmount() <= 0)
        return false;

    if (availableWater < request.getRequestedAmount())
        return false;

    double shortage =
        area.getRequiredWater() - area.getAllocatedWater();

    if (shortage <= 0)
        return false;

    if (request.getRequestedAmount() > shortage)
        return false;

    return true;
}

// Admin Review
bool RequestManager::reviewRequest(
    WaterRequest& request,
    ResidentialArea& area,
    WaterSupply& supply,
    bool adminApproved)
{
    if (request.getStatus() != RequestStatus::Pending)
        return false;

    if (!validateRequest(
        request, area, supply.getTotalAvailable()))
    {
        request.setStatus(RequestStatus::Rejected);
        return false;
    }

    if (!adminApproved)
    {
        request.setStatus(RequestStatus::Rejected);
        return false;
    }

    // Update area's allocated water
    area.setAllocatedWater(
        area.getAllocatedWater() + request.getRequestedAmount());

    // Deduct water from supply and tank
    supply.deductWater(request.getRequestedAmount());

    request.setStatus(RequestStatus::Approved);

    return true;
}
