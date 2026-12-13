#pragma once
class IGimmickGroup {
public:
	virtual ~IGimmickGroup() = default;

	virtual void Reset() = 0;
	virtual void Clear() = 0;
	virtual void SaveInitialState() = 0;
};

