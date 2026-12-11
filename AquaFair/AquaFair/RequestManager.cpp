#include "RequestManager.h"

// System Validation
bool RequestManager::validateRequest(
    const WaterRequest& request,
    const ResidentialArea& area,
    double availableWater)
{
    // Check correct area
    if (request.getAreaId() != area.getId())
        return false;

    // Check requested amount
    if (request.getRequestedAmount() <= 0)
        return false;

    // Check available water
    if (availableWater < request.getRequestedAmount())
        return false;

    // Check remaining shortage
    double shortage =
        area.getRequiredWater() - area.getAllocatedWater();

    if (shortage <= 0)
        return false;

    // Request cannot exceed actual shortage
    if (request.getRequestedAmount() > shortage)
        return false;

    return true;
}

// Admin Review
bool RequestManager::reviewRequest(
    WaterRequest& request,
    ResidentialArea& area,
    double& availableWater,
    bool adminApproved)
{
    if (request.getStatus() != RequestStatus::Pending)
        return false;

    // System validation
    if (!validateRequest(request, area, availableWater))
    {
        request.setStatus(RequestStatus::Rejected);
        return false;
    }

    // Admin decision
    if (!adminApproved)
    {
        request.setStatus(RequestStatus::Rejected);
        return false;
    }

    // Allocate requested water
    area.setAllocatedWater(
        area.getAllocatedWater() + request.getRequestedAmount());

    availableWater -= request.getRequestedAmount();

    request.setStatus(RequestStatus::Approved);

    return true;
}