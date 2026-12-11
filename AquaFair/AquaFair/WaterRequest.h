#pragma once
#include <string>
using namespace std;

enum class UrgencyLevel
{
    Low,
    Medium,
    High,
    Critical
};

enum class RequestStatus
{
    Pending,
    Approved,
    Rejected
};

class WaterRequest
{
private:
    int requestId;
    int areaId;
    string areaName;
    double requestedAmount;
    string reason;
    UrgencyLevel urgency;
    RequestStatus status;

public:
    WaterRequest(int requestId, int areaId, string areaName,
        double requestedAmount, string reason, UrgencyLevel urgency);

    int getRequestId() const;
    int getAreaId() const;
    string getAreaName() const;
    double getRequestedAmount() const;
    string getReason() const;
    UrgencyLevel getUrgency() const;
    RequestStatus getStatus() const;

    void setStatus(RequestStatus newStatus);
};