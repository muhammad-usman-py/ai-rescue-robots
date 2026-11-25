#include "statistics.h"
#include <fstream>
#include <ostream>
#include <iomanip>
#include <locale>
#include <stdexcept>

struct Totals {
    int states[6] = {}, responded = 0, maxResponse = 0, conflicts = 0, assignments = 0, releases = 0, reassignments = 0;
    long long responseTotal = 0, online = 0, active = 0;
    double distance = 0, consumed = 0, recharged = 0;
};

Totals collect(const Scenario& s) {
    Totals t;
    for (int i = 0; i < s.requests.size(); ++i) {
        const RescueRequest& q = s.requests[i];
        ++t.states[q.state];
        if (q.firstArrivalTime >= 0) {
            int response = q.firstArrivalTime - q.reportTime;
            ++t.responded;
            t.responseTotal += response;
            if (response > t.maxResponse) {
                t.maxResponse = response;
            }
        }
        t.conflicts += q.conflictCount;
        t.assignments += q.assignmentCount;
        t.releases += q.releaseCount;
        if (q.assignmentCount > 1) {
            t.reassignments += q.assignmentCount - 1;
        }
    }
    for (int i = 0; i < s.robots.size(); ++i) {
        const Robot& r = s.robots[i];
        t.online += r.onlineTicks;
        t.active += r.travelTicks + r.workTicks + r.chargingTicks;
        t.distance += r.movementCost;
        t.consumed += r.batteryConsumed;
        t.recharged += r.energyRecharged;
    }
    return t;
}

void Statistics::printSummary(const Scenario& s, int ticks, std::ostream& out) const {
    Totals t = collect(s);
    out << "Scenario: " << s.name << " | ticks: " << ticks << '/' << s.parameters.maxSteps << '\n'
        << "Completed: " << t.states[REQUEST_COMPLETED] << " | failed: " << t.states[REQUEST_FAILED]
        << " | remaining: " << s.requests.size() - t.states[REQUEST_COMPLETED] - t.states[REQUEST_FAILED] << '\n'
        << "Average response: " << (t.responded ? static_cast<double>(t.responseTotal) / t.responded : 0)
        << " | max response: " << t.maxResponse << " | responded: " << t.responded << '\n'
        << "Movement cost: " << t.distance << " | battery consumed: " << t.consumed
        << " | recharged: " << t.recharged << '\n';
}

void Statistics::writeSummary(const Scenario& s, int ticks, double seconds, const char* path) const {
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("Cannot open summary file");
    }
    out.imbue(std::locale::classic());
    out << std::setprecision(17);

    Totals t = collect(s);
    out << "metric,value\n";
    out << "ticks_executed," << ticks << "\nmax_steps," << s.parameters.maxSteps
        << "\nlocations," << s.environment.locations.size() << "\nconnections," << s.environment.connections.size()
        << "\nrobots," << s.robots.size() << "\nrequests," << s.requests.size() << '\n';

    for (int i = 0; i < 6; ++i) {
        out << requestStateName(i) << ',' << t.states[i] << '\n';
    }

    out << "remaining," << s.requests.size() - t.states[REQUEST_COMPLETED] - t.states[REQUEST_FAILED]
        << "\nresponded," << t.responded
        << "\naverage_response_ticks," << (t.responded ? static_cast<double>(t.responseTotal) / t.responded : 0)
        << "\nmax_response_ticks," << t.maxResponse
        << "\nutilization," << (t.online ? static_cast<double>(t.active) / t.online : 0)
        << "\nmovement_cost," << t.distance << "\nbattery_consumed," << t.consumed
        << "\nenergy_recharged," << t.recharged << "\nconflicts," << t.conflicts
        << "\nassignments," << t.assignments << "\nreleases," << t.releases
        << "\nreassignments," << t.reassignments << "\nexecution_seconds," << seconds << '\n';

    for (int i = 0; i < s.robots.size(); ++i) {
        const Robot& r = s.robots[i];
        out << "robot_" << r.id << "_online_ticks," << r.onlineTicks << '\n'
            << "robot_" << r.id << "_travel_ticks," << r.travelTicks << '\n'
            << "robot_" << r.id << "_work_ticks," << r.workTicks << '\n'
            << "robot_" << r.id << "_charging_ticks," << r.chargingTicks << '\n'
            << "robot_" << r.id << "_utilization," << (r.onlineTicks ? static_cast<double>(r.travelTicks + r.workTicks + r.chargingTicks) / r.onlineTicks : 0) << '\n'
            << "robot_" << r.id << "_final_battery," << r.battery << '\n';
    }

    out.flush();
    if (!out) {
        throw std::runtime_error("Summary write failed");
    }
}