#pragma once
#include <cmath>
#include <string>
#include <vector>

// Google Maps Encoded Polyline Algorithm Format dekódoló.
// Az encoded polyline a Google Maps Directions API valaszabol (overview_polyline.points)
// vagy Google Maps exportokbol szarmazhat.
struct GeoPoint {
    double lat = 0.0;
    double lng = 0.0;
};

inline std::vector<GeoPoint> DecodeGooglePolyline(const std::string& encoded, bool& ok) {
    std::vector<GeoPoint> points;
    ok = false;
    size_t i = 0;
    int lat = 0, lng = 0;
    while (i < encoded.size()) {
        if (points.size() > 4000) return points;
        for (int pass = 0; pass < 2; pass++) {
            int shift = 0;
            int result = 0;
            int b = 0;
            do {
                if (i >= encoded.size()) return points;
                unsigned char c = (unsigned char)encoded[i++];
                if (c < 63 || c > 126) return points;
                b = c - 63;
                result |= (b & 0x1f) << shift;
                shift += 5;
                if (shift > 35) return points;
            } while (b >= 0x20);
            int delta = (result & 1) ? ~(result >> 1) : (result >> 1);
            if (pass == 0) lat += delta;
            else lng += delta;
        }
        GeoPoint p;
        p.lat = lat / 1e5;
        p.lng = lng / 1e5;
        points.push_back(p);
    }
    ok = !points.empty();
    return points;
}

inline double RouteDistanceKm(const std::vector<GeoPoint>& pts) {
    if (pts.size() < 2) return 0.0;
    const double R = 6371.0;
    const double kPi = 3.14159265358979323846;
    double total = 0.0;
    for (size_t i = 1; i < pts.size(); i++) {
        double lat1 = pts[i - 1].lat * kPi / 180.0;
        double lat2 = pts[i].lat * kPi / 180.0;
        double dLat = (pts[i].lat - pts[i - 1].lat) * kPi / 180.0;
        double dLng = (pts[i].lng - pts[i - 1].lng) * kPi / 180.0;
        double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
                   std::cos(lat1) * std::cos(lat2) * std::sin(dLng / 2) * std::sin(dLng / 2);
        double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));
        total += R * c;
    }
    return total;
}

inline std::string DefaultRoutePolyline() {
    // Budapest: Clark Ádám tér -> Lánchíd -> Andrássy út -> Hősök tere -> Városliget
    return "{|{`HgxesBkCoP{E_X{Tsg@oP{m@c[gw@_X{m@{T_X";
}
