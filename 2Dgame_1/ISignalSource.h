#pragma once
class ISignalSource {
public:
	virtual ~ISignalSource() = default;
	virtual int GetSignalId() const = 0;
	virtual bool IsSignalActive() const  = 0;

};