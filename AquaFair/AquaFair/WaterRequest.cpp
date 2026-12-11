#include "WaterRequest.h"

WaterRequest::WaterRequest(int requestId, int areaId,
    string areaName, double requestedAmount,
    string reason, UrgencyLevel urgency)
{
    this->requestId = requestId;
    this->areaId = areaId;
    this->areaName = areaName;
    this->requestedAmount = requestedAmount;
    this->reason = reason;
    this->urgency = urgency;
    this->status = RequestStatus::Pending;
}

int WaterRequest::getRequestId() const
{
    return requestId;
}

int WaterRequest::getAreaId() const
{
    return areaId;
}

string WaterRequest::getAreaName() const
{
    return areaName;
}

double WaterRequest::getRequestedAmount() const
{
    return requestedAmount;
}

string WaterRequest::getReason() const
{
    return reason;
}

UrgencyLevel WaterRequest::getUrgency() const
{
    return urgency;
}

RequestStatus WaterRequest::getStatus() const
{
    return status;
}

void WaterRequest::setStatus(RequestStatus newStatus)
{
    status = newStatus;
}