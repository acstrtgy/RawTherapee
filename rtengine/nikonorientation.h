/* -*- C++ -*-
 *
 *  This file is part of RawTherapee.
 *
 *  RawTherapee is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  RawTherapee is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with RawTherapee.  If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#include <cstddef>
#include <string>

namespace rtengine
{

/**
 * Attitude of the camera at the time of exposure, as measured by the
 * camera's own level sensor.
 */
struct CameraLevel {
    /** True if the camera recorded a usable attitude. */
    bool valid = false;
    /**
     * Rotation of the camera around its optical axis in degrees, measured
     * from the nearest upright, sideways or upside-down position. Positive
     * values are clockwise as seen from behind the camera.
     */
    double roll = 0.0;
    /**
     * Elevation of the optical axis above the horizon in degrees. Positive
     * values mean the camera pointed upwards.
     */
    double pitch = 0.0;
};

/**
 * Reads the roll, pitch and yaw angles from the encrypted ShotInfo block
 * (maker note tag 0x0091) of a Nikon Z camera.
 *
 * @param shot_info the raw, still encrypted, value of the tag
 * @param size the size of the value in bytes
 * @param model the camera model, for example "NIKON Z f"
 * @param serial the camera serial number as stored in the maker note
 * @param shutter_count the shutter count as stored in the maker note
 * @param roll_angle, pitch_angle, yaw_angle the angles in degrees, each in
 *        the range (-180, 180]
 * @return true if the block has a known layout and the angles were read
 */
bool decodeNikonOrientation(
    const unsigned char *shot_info,
    std::size_t size,
    const std::string &model,
    const std::string &serial,
    unsigned long shutter_count,
    double &roll_angle,
    double &pitch_angle,
    double &yaw_angle);

/**
 * Converts the three angles a Nikon camera records into the attitude of the
 * camera. The three angles describe the direction of gravity in the camera's
 * frame: roll is the rotation around the optical axis, pitch the rotation
 * around the sensor's long side and yaw the rotation around its short side.
 * Pitch is ill-conditioned when the camera is held sideways and yaw is
 * ill-conditioned when it is held upright, so the better one is used.
 */
CameraLevel cameraLevelFromNikonAngles(double roll_angle, double pitch_angle, double yaw_angle);

} // namespace rtengine
