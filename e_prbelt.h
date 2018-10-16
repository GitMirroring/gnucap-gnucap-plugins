#pragma once
#include <e_elemnt.h>
#include "u_probe.h"


class PRB_ELT : public ELEMENT {
	// this should probably go to e_base.h
	//
public:
	virtual PROBE_BASE const* new_probe(std::string const& s) const
	{
		return NULL;
	}
};
