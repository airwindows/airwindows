/* ========================================
 *  Dynamics4 - Dynamics4.h
 *  Copyright (c) airwindows, Airwindows uses the MIT license
 * ======================================== */

#ifndef __Dynamics4_H
#include "Dynamics4.h"
#endif

AudioEffect* createEffectInstance(audioMasterCallback audioMaster) {return new Dynamics4(audioMaster);}

Dynamics4::Dynamics4(audioMasterCallback audioMaster) :
    AudioEffectX(audioMaster, kNumPrograms, kNumParameters)
{
	MOR = 0.1;
	RAT = 0.0;
	ATK = 0.382;
	RLS = 0.618;
	
	for (int x = 0; x < bez_total; x++) bezComp[x] = 0.0;
	//Dynamics3
	
	for (int x = 0; x < bip_total; x++) bip[x] = 0.0;
	bip_delta = 0.0;
	
	fpdL = 1.0; while (fpdL < 16386) fpdL = rand()*UINT32_MAX;
	fpdR = 1.0; while (fpdR < 16386) fpdR = rand()*UINT32_MAX;
	//this is reset: values being initialized only once. Startup values, whatever they are.
	
    _canDo.insert("plugAsChannelInsert"); // plug-in can be used as a channel insert effect.
    _canDo.insert("plugAsSend"); // plug-in can be used as a send effect.
    _canDo.insert("x2in2out"); 
    setNumInputs(kNumInputs);
    setNumOutputs(kNumOutputs);
    setUniqueID(kUniqueId);
    canProcessReplacing();     // supports output replacing
    canDoubleReplacing();      // supports double precision processing
	programsAreChunks(true);
    vst_strncpy (_programName, "Default", kVstMaxProgNameLen); // default program name
}

Dynamics4::~Dynamics4() {}
VstInt32 Dynamics4::getVendorVersion () {return 1000;}
void Dynamics4::setProgramName(char *name) {vst_strncpy (_programName, name, kVstMaxProgNameLen);}
void Dynamics4::getProgramName(char *name) {vst_strncpy (name, _programName, kVstMaxProgNameLen);}
//airwindows likes to ignore this stuff. Make your own programs, and make a different plugin rather than
//trying to do versioning and preventing people from using older versions. Maybe they like the old one!

static float pinParameter(float data)
{
	if (data < 0.0f) return 0.0f;
	if (data > 1.0f) return 1.0f;
	return data;
}

VstInt32 Dynamics4::getChunk (void** data, bool isPreset)
{
	float *chunkData = (float *)calloc(kNumParameters, sizeof(float));
	chunkData[0] = MOR;
	chunkData[1] = RAT;
	chunkData[2] = ATK;
	chunkData[3] = RLS;
	/* Note: The way this is set up, it will break if you manage to save settings on an Intel
	 machine and load them on a PPC Mac. However, it's fine if you stick to the machine you 
	 started with. */
	
	*data = chunkData;
	return kNumParameters * sizeof(float);
}

VstInt32 Dynamics4::setChunk (void* data, VstInt32 byteSize, bool isPreset)
{	
	float *chunkData = (float *)data;
	MOR = pinParameter(chunkData[0]);
	RAT = pinParameter(chunkData[1]);
	ATK = pinParameter(chunkData[2]);
	RLS = pinParameter(chunkData[3]);
	/* We're ignoring byteSize as we found it to be a filthy liar */
	
	/* calculate any other fields you need here - you could copy in 
	 code from setParameter() here. */
	return 0;
}

void Dynamics4::setParameter(VstInt32 index, float value) {
    switch (index) {
        case kParamMOR: MOR = value; break;
        case kParamRAT: RAT = value; break;
        case kParamATK: ATK = value; break;
        case kParamRLS: RLS = value; break;
        default: throw; // unknown parameter, shouldn't happen!
    }
}

float Dynamics4::getParameter(VstInt32 index) {
    switch (index) {
        case kParamMOR: return MOR; break;
        case kParamRAT: return RAT; break;
        case kParamATK: return ATK; break;
        case kParamRLS: return RLS; break;
        default: break; // unknown parameter, shouldn't happen!
    } return 0.0; //we only need to update the relevant name, this is simple to manage
}

void Dynamics4::getParameterName(VstInt32 index, char *text) {
    switch (index) {
        case kParamMOR: vst_strncpy (text, "Drive", kVstMaxParamStrLen); break;
		case kParamRAT: vst_strncpy (text, "Comp", kVstMaxParamStrLen); break;
		case kParamATK: vst_strncpy (text, "Attack", kVstMaxParamStrLen); break;
		case kParamRLS: vst_strncpy (text, "Release", kVstMaxParamStrLen); break;
        default: break; // unknown parameter, shouldn't happen!
    } //this is our labels for displaying in the VST host
}

void Dynamics4::getParameterDisplay(VstInt32 index, char *text) {
    switch (index) {
        case kParamMOR: float2string (MOR, text, kVstMaxParamStrLen); break;
        case kParamRAT: float2string (RAT, text, kVstMaxParamStrLen); break;
        case kParamATK: float2string (ATK, text, kVstMaxParamStrLen); break;
        case kParamRLS: float2string (RLS, text, kVstMaxParamStrLen); break;
        default: break; // unknown parameter, shouldn't happen!
	} //this displays the values and handles 'popups' where it's discrete choices
}

void Dynamics4::getParameterLabel(VstInt32 index, char *text) {
    switch (index) {
        case kParamMOR: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamRAT: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamATK: vst_strncpy (text, "", kVstMaxParamStrLen); break;
        case kParamRLS: vst_strncpy (text, "", kVstMaxParamStrLen); break;
		default: break; // unknown parameter, shouldn't happen!
    }
}

VstInt32 Dynamics4::canDo(char *text) 
{ return (_canDo.find(text) == _canDo.end()) ? -1: 1; } // 1 = yes, -1 = no, 0 = don't know

bool Dynamics4::getEffectName(char* name) {
    vst_strncpy(name, "Dynamics4", kVstMaxProductStrLen); return true;
}

VstPlugCategory Dynamics4::getPlugCategory() {return kPlugCategEffect;}

bool Dynamics4::getProductString(char* text) {
  	vst_strncpy (text, "airwindows Dynamics4", kVstMaxProductStrLen); return true;
}

bool Dynamics4::getVendorString(char* text) {
  	vst_strncpy (text, "airwindows", kVstMaxVendorStrLen); return true;
}
