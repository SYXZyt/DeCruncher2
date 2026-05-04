#pragma once
#include <cstdint>
#include <string>
#include <sstream>

namespace DeCruncher
{
	struct Version
	{
		uint8_t major;
		uint8_t minor;
		uint8_t patch;

		static const Version Current;

		Version NoPatch() const {
			return Version(major, minor, 0);
		}

		uint32_t PackedVersion() const
		{
			return ((uint32_t)major << 16) |
				((uint32_t)minor << 8) |
				(uint32_t)patch;
		}

		bool operator<(const Version& other) const
		{
			if (major != other.major)
				return major < other.major;

			if (minor != other.minor)
				return minor < other.minor;

			return patch < other.patch;
		}

		bool operator>(const Version& other) const
		{
			if (major != other.major)
				return major > other.major;

			if (minor != other.minor)
				return minor > other.minor;

			return patch > other.patch;
		}

		bool operator<=(const Version& other) const
		{
			return *this < other || *this == other;
		}

		bool operator>=(const Version& other) const
		{
			return *this > other || *this == other;
		}

		bool operator==(const Version& other) const
		{
			return PackedVersion() == other.PackedVersion();
		}

		bool operator!=(const Version& other) const
		{
			return !(*this == other);
		}

		bool Equals(const Version& other) const
		{
			return *this == other;
		}

		std::string ToString() const
		{
			std::ostringstream oss;
			oss << (int)major << "."
				<< (int)minor << "."
				<< (int)patch;

			return oss.str();
		}

		Version(uint32_t packed) :
			major((packed >> 16) & 0xFF),
			minor((packed >> 8) & 0xFF),
			patch(packed & 0xFF) {
		}

		Version(uint8_t maj, uint8_t min, uint8_t pat)
			: major(maj), minor(min), patch(pat) {
		}
	};
}