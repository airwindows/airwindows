/* ========================================
 *  MidBump - MidBump.h
 *  Copyright (c) airwindows, Airwindows uses the MIT license
 * ======================================== */

#ifndef __MidBump_H
#include "MidBump.h"
#endif

void MidBump::processReplacing(float **inputs, float **outputs, VstInt32 sampleFrames) 
{
    float* in1  =  inputs[0];
    float* in2  =  inputs[1];
    float* out1 = outputs[0];
    float* out2 = outputs[1];

	double overallscale = 1.0;
	overallscale /= 48000.0;
	overallscale *= getSampleRate();
	bool oversample = (overallscale < 1.2);
	
	double highG = HIG;
	double highF = (pow(HIF+0.618,2.0))/overallscale;
	double highQ = 0.51-(HIQ*((highG*0.125)+0.875)*0.5);
	if (highG > 0.0) highG = sqrt((pow(highG,3.0)/highF)/highQ);
	if (oversample) highF *= 0.5;
	
	double midG = HMG;
	double midF = ((pow(HMF+0.1,3.0))*0.07)/overallscale;
	double midQ = 0.251-(HMQ*((midG*0.125)+0.875)*0.25);
	if (midG > 0.0) midG = sqrt((pow(midG,3.0)/midF)/midQ);
	
	double lowG = LSG;
	double lowF = (pow(LSF+0.25,4.0)*0.00015)/overallscale;
	double lowQ = 0.1251-(LSQ*((lowG*0.125)+0.875)*0.125);
	if (lowG > 0.0) lowG = sqrt((pow(lowG,3.0)/lowF)/lowQ);
	
	double mbpPad = 1.0/fmin(1.0+highG+midG+lowG,1.0);
	
    while (--sampleFrames >= 0)
    {
		double inputSampleL = *in1;
		double inputSampleR = *in2;
		if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
		if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
		
		//begin MidBump
		double mbpSample = inputSampleL; //we need a clean reference
		inputSampleL *= mbpPad;
		if (oversample) {
			mbp[mbp_highNL] = highF*mbp[mbp_highOL] + mbp[mbp_highNL];
			mbp[mbp_highOL] = highF*(highQ*(mbp[mbp_highLastL]+mbpSample)*0.5)-mbp[mbp_highNL]-(highQ*mbp[mbp_highOL]) + mbp[mbp_highOL];
			mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
			mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
			mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
			mbp[mbp_highLastL] = mbpSample;
		}
		mbp[mbp_highNL] = highF*mbp[mbp_highOL] + mbp[mbp_highNL];
		mbp[mbp_highOL] = highF*(highQ*mbpSample)-mbp[mbp_highNL]-(highQ*mbp[mbp_highOL]) + mbp[mbp_highOL];
		mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
		mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
		mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
		inputSampleL = mbp[mbp_highCL]*highG + inputSampleL;
		mbp[mbp_midNL] = midF*mbp[mbp_midOL] + mbp[mbp_midNL]; //mid peak
		mbp[mbp_midOL] = midF*(midQ*mbpSample)-mbp[mbp_midNL]-(midQ*mbp[mbp_midOL]) + mbp[mbp_midOL];
		mbp[mbp_midAL] = 0.5*mbp[mbp_midAL] + mbp[mbp_midOL];
		mbp[mbp_midBL] = 0.5*mbp[mbp_midBL] + mbp[mbp_midAL];
		mbp[mbp_midCL] = 0.5*mbp[mbp_midCL] + mbp[mbp_midBL];
		mbp[mbp_midDL] = 0.5*mbp[mbp_midDL] + mbp[mbp_midCL];
		inputSampleL = mbp[mbp_midDL]*midG + inputSampleL;
		mbp[mbp_lowNL] = lowF*mbp[mbp_lowOL] + mbp[mbp_lowNL]; //low peak
		mbp[mbp_lowOL] = lowF*(lowQ*mbpSample)-mbp[mbp_lowNL]-(lowQ*mbp[mbp_lowOL]) + mbp[mbp_lowOL];
		mbp[mbp_lowAL] = 0.5*mbp[mbp_lowAL] + mbp[mbp_lowOL];
		mbp[mbp_lowBL] = 0.5*mbp[mbp_lowBL] + mbp[mbp_lowAL];
		mbp[mbp_lowCL] = 0.5*mbp[mbp_lowCL] + mbp[mbp_lowBL];
		mbp[mbp_lowDL] = 0.5*mbp[mbp_lowDL] + mbp[mbp_lowCL];
		mbp[mbp_lowEL] = 0.5*mbp[mbp_lowEL] + mbp[mbp_lowDL];
		inputSampleL = mbp[mbp_lowEL]*lowG + inputSampleL;
		
		mbpSample = inputSampleR; //we need a clean reference
		inputSampleR *= mbpPad;
		if (oversample) {
			mbp[mbp_highNR] = highF*mbp[mbp_highOR] + mbp[mbp_highNR];
			mbp[mbp_highOR] = highF*(highQ*(mbp[mbp_highLastR]+mbpSample)*0.5)-mbp[mbp_highNR]-(highQ*mbp[mbp_highOR]) + mbp[mbp_highOR];
			mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
			mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
			mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
			mbp[mbp_highLastR] = mbpSample;
		}
		mbp[mbp_highNR] = highF*mbp[mbp_highOR] + mbp[mbp_highNR];
		mbp[mbp_highOR] = highF*(highQ*mbpSample)-mbp[mbp_highNR]-(highQ*mbp[mbp_highOR]) + mbp[mbp_highOR];
		mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
		mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
		mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
		inputSampleR = mbp[mbp_highCR]*highG + inputSampleR;
		mbp[mbp_midNR] = midF*mbp[mbp_midOR] + mbp[mbp_midNR]; //mid peak
		mbp[mbp_midOR] = midF*(midQ*mbpSample)-mbp[mbp_midNR]-(midQ*mbp[mbp_midOR]) + mbp[mbp_midOR];
		mbp[mbp_midAR] = 0.5*mbp[mbp_midAR] + mbp[mbp_midOR];
		mbp[mbp_midBR] = 0.5*mbp[mbp_midBR] + mbp[mbp_midAR];
		mbp[mbp_midCR] = 0.5*mbp[mbp_midCR] + mbp[mbp_midBR];
		mbp[mbp_midDR] = 0.5*mbp[mbp_midDR] + mbp[mbp_midCR];
		inputSampleR = mbp[mbp_midDR]*midG + inputSampleR;
		mbp[mbp_lowNR] = lowF*mbp[mbp_lowOR] + mbp[mbp_lowNR]; //low peak
		mbp[mbp_lowOR] = lowF*(lowQ*mbpSample)-mbp[mbp_lowNR]-(lowQ*mbp[mbp_lowOR]) + mbp[mbp_lowOR];
		mbp[mbp_lowAR] = 0.5*mbp[mbp_lowAR] + mbp[mbp_lowOR];
		mbp[mbp_lowBR] = 0.5*mbp[mbp_lowBR] + mbp[mbp_lowAR];
		mbp[mbp_lowCR] = 0.5*mbp[mbp_lowCR] + mbp[mbp_lowBR];
		mbp[mbp_lowDR] = 0.5*mbp[mbp_lowDR] + mbp[mbp_lowCR];
		mbp[mbp_lowER] = 0.5*mbp[mbp_lowER] + mbp[mbp_lowDR];
		inputSampleR = mbp[mbp_lowER]*lowG + inputSampleR;
		//end MidBump
		
		//begin 32 bit stereo floating point dither
		int expon; frexpf((float)inputSampleL, &expon);
		fpdL ^= fpdL << 13; fpdL ^= fpdL >> 17; fpdL ^= fpdL << 5;
		inputSampleL += ((double(fpdL)-uint32_t(0x7fffffff))  * 3.553e-44l *  pow(2,expon+62));
		frexpf((float)inputSampleR, &expon);
		fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;
		if (fpdL-fpdR < 1073741824 || fpdR-fpdL < 1073741824) {
			fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;}
		inputSampleR += ((double(fpdR)-uint32_t(0x7fffffff))  * 3.553e-44l *  pow(2,expon+62));
		
		*out1 = inputSampleL;
		*out2 = inputSampleR;

		in1++;
		in2++;
		out1++;
		out2++;
    }
}

void MidBump::processDoubleReplacing(double **inputs, double **outputs, VstInt32 sampleFrames) 
{
    double* in1  =  inputs[0];
    double* in2  =  inputs[1];
    double* out1 = outputs[0];
    double* out2 = outputs[1];

	double overallscale = 1.0;
	overallscale /= 48000.0;
	overallscale *= getSampleRate();
	bool oversample = (overallscale < 1.2);
	
	double highG = HIG;
	double highF = (pow(HIF+0.618,2.0))/overallscale;
	double highQ = 0.51-(HIQ*((highG*0.125)+0.875)*0.5);
	if (highG > 0.0) highG = sqrt((pow(highG,3.0)/highF)/highQ);
	if (oversample) highF *= 0.5;
	
	double midG = HMG;
	double midF = ((pow(HMF+0.1,3.0))*0.07)/overallscale;
	double midQ = 0.251-(HMQ*((midG*0.125)+0.875)*0.25);
	if (midG > 0.0) midG = sqrt((pow(midG,3.0)/midF)/midQ);
	
	double lowG = LSG;
	double lowF = (pow(LSF+0.25,4.0)*0.00015)/overallscale;
	double lowQ = 0.1251-(LSQ*((lowG*0.125)+0.875)*0.125);
	if (lowG > 0.0) lowG = sqrt((pow(lowG,3.0)/lowF)/lowQ);
	
	double mbpPad = 1.0/fmin(1.0+highG+midG+lowG,1.0);
	
    while (--sampleFrames >= 0)
    {
		double inputSampleL = *in1;
		double inputSampleR = *in2;
		if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
		if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
		
		//begin MidBump
		double mbpSample = inputSampleL; //we need a clean reference
		inputSampleL *= mbpPad;
		if (oversample) {
			mbp[mbp_highNL] = highF*mbp[mbp_highOL] + mbp[mbp_highNL];
			mbp[mbp_highOL] = highF*(highQ*(mbp[mbp_highLastL]+mbpSample)*0.5)-mbp[mbp_highNL]-(highQ*mbp[mbp_highOL]) + mbp[mbp_highOL];
			mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
			mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
			mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
			mbp[mbp_highLastL] = mbpSample;
		}
		mbp[mbp_highNL] = highF*mbp[mbp_highOL] + mbp[mbp_highNL];
		mbp[mbp_highOL] = highF*(highQ*mbpSample)-mbp[mbp_highNL]-(highQ*mbp[mbp_highOL]) + mbp[mbp_highOL];
		mbp[mbp_highAL] = 0.5*mbp[mbp_highAL] + mbp[mbp_highOL];
		mbp[mbp_highBL] = 0.5*mbp[mbp_highBL] + mbp[mbp_highAL];
		mbp[mbp_highCL] = 0.5*mbp[mbp_highCL] + mbp[mbp_highBL];
		inputSampleL = mbp[mbp_highCL]*highG + inputSampleL;
		mbp[mbp_midNL] = midF*mbp[mbp_midOL] + mbp[mbp_midNL]; //mid peak
		mbp[mbp_midOL] = midF*(midQ*mbpSample)-mbp[mbp_midNL]-(midQ*mbp[mbp_midOL]) + mbp[mbp_midOL];
		mbp[mbp_midAL] = 0.5*mbp[mbp_midAL] + mbp[mbp_midOL];
		mbp[mbp_midBL] = 0.5*mbp[mbp_midBL] + mbp[mbp_midAL];
		mbp[mbp_midCL] = 0.5*mbp[mbp_midCL] + mbp[mbp_midBL];
		mbp[mbp_midDL] = 0.5*mbp[mbp_midDL] + mbp[mbp_midCL];
		inputSampleL = mbp[mbp_midDL]*midG + inputSampleL;
		mbp[mbp_lowNL] = lowF*mbp[mbp_lowOL] + mbp[mbp_lowNL]; //low peak
		mbp[mbp_lowOL] = lowF*(lowQ*mbpSample)-mbp[mbp_lowNL]-(lowQ*mbp[mbp_lowOL]) + mbp[mbp_lowOL];
		mbp[mbp_lowAL] = 0.5*mbp[mbp_lowAL] + mbp[mbp_lowOL];
		mbp[mbp_lowBL] = 0.5*mbp[mbp_lowBL] + mbp[mbp_lowAL];
		mbp[mbp_lowCL] = 0.5*mbp[mbp_lowCL] + mbp[mbp_lowBL];
		mbp[mbp_lowDL] = 0.5*mbp[mbp_lowDL] + mbp[mbp_lowCL];
		mbp[mbp_lowEL] = 0.5*mbp[mbp_lowEL] + mbp[mbp_lowDL];
		inputSampleL = mbp[mbp_lowEL]*lowG + inputSampleL;
		
		mbpSample = inputSampleR; //we need a clean reference
		inputSampleR *= mbpPad;
		if (oversample) {
			mbp[mbp_highNR] = highF*mbp[mbp_highOR] + mbp[mbp_highNR];
			mbp[mbp_highOR] = highF*(highQ*(mbp[mbp_highLastR]+mbpSample)*0.5)-mbp[mbp_highNR]-(highQ*mbp[mbp_highOR]) + mbp[mbp_highOR];
			mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
			mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
			mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
			mbp[mbp_highLastR] = mbpSample;
		}
		mbp[mbp_highNR] = highF*mbp[mbp_highOR] + mbp[mbp_highNR];
		mbp[mbp_highOR] = highF*(highQ*mbpSample)-mbp[mbp_highNR]-(highQ*mbp[mbp_highOR]) + mbp[mbp_highOR];
		mbp[mbp_highAR] = 0.5*mbp[mbp_highAR] + mbp[mbp_highOR];
		mbp[mbp_highBR] = 0.5*mbp[mbp_highBR] + mbp[mbp_highAR];
		mbp[mbp_highCR] = 0.5*mbp[mbp_highCR] + mbp[mbp_highBR];
		inputSampleR = mbp[mbp_highCR]*highG + inputSampleR;
		mbp[mbp_midNR] = midF*mbp[mbp_midOR] + mbp[mbp_midNR]; //mid peak
		mbp[mbp_midOR] = midF*(midQ*mbpSample)-mbp[mbp_midNR]-(midQ*mbp[mbp_midOR]) + mbp[mbp_midOR];
		mbp[mbp_midAR] = 0.5*mbp[mbp_midAR] + mbp[mbp_midOR];
		mbp[mbp_midBR] = 0.5*mbp[mbp_midBR] + mbp[mbp_midAR];
		mbp[mbp_midCR] = 0.5*mbp[mbp_midCR] + mbp[mbp_midBR];
		mbp[mbp_midDR] = 0.5*mbp[mbp_midDR] + mbp[mbp_midCR];
		inputSampleR = mbp[mbp_midDR]*midG + inputSampleR;
		mbp[mbp_lowNR] = lowF*mbp[mbp_lowOR] + mbp[mbp_lowNR]; //low peak
		mbp[mbp_lowOR] = lowF*(lowQ*mbpSample)-mbp[mbp_lowNR]-(lowQ*mbp[mbp_lowOR]) + mbp[mbp_lowOR];
		mbp[mbp_lowAR] = 0.5*mbp[mbp_lowAR] + mbp[mbp_lowOR];
		mbp[mbp_lowBR] = 0.5*mbp[mbp_lowBR] + mbp[mbp_lowAR];
		mbp[mbp_lowCR] = 0.5*mbp[mbp_lowCR] + mbp[mbp_lowBR];
		mbp[mbp_lowDR] = 0.5*mbp[mbp_lowDR] + mbp[mbp_lowCR];
		mbp[mbp_lowER] = 0.5*mbp[mbp_lowER] + mbp[mbp_lowDR];
		inputSampleR = mbp[mbp_lowER]*lowG + inputSampleR;
		//end MidBump
		
		//begin 64 bit stereo floating point dither
		//int expon; frexp((double)inputSampleL, &expon);
		fpdL ^= fpdL << 13; fpdL ^= fpdL >> 17; fpdL ^= fpdL << 5;
		//inputSampleL += ((double(fpdL)-uint32_t(0x7fffffff)) * 3.553e-44l * pow(2,expon+62));
		//frexp((double)inputSampleR, &expon);
		fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;
		if (fpdL-fpdR < 1073741824 || fpdR-fpdL < 1073741824) {
			fpdR ^= fpdR << 13; fpdR ^= fpdR >> 17; fpdR ^= fpdR << 5;}
		//inputSampleR += ((double(fpdR)-uint32_t(0x7fffffff)) * 3.553e-44l  * pow(2,expon+62));
		//end 64 bit stereo floating point dither
		
		*out1 = inputSampleL;
		*out2 = inputSampleR;

		in1++;
		in2++;
		out1++;
		out2++;
    }
}
