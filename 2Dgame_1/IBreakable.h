#pragma once
struct AudioManager;

enum class BreakContactType {
	Touch,BottomOverlap,UpwardHit,BallHit
};

struct ContactInfo
{
	BreakContactType type;
};

class IBreakable {
public:
	virtual ~IBreakable() = default;
	virtual bool IsBroken() const = 0;
	virtual void OnContact(const ContactInfo& contact, AudioManager& audio) = 0;
};
