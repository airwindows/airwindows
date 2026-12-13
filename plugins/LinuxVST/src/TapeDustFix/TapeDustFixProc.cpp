/* ========================================
 *  TapeDustFix - TapeDustFix.h
 *  Copyright (c) airwindows, Airwindows uses the MIT license
 * ======================================== */

#ifndef __TapeDustFix_H
#include "TapeDustFix.h"
#endif

void TapeDustFix::processReplacing(float **inputs, float **outputs, VstInt32 sampleFrames) 
{
    float* in1  =  inputs[0];
    float* in2  =  inputs[1];
    float* out1 = outputs[0];
    float* out2 = outputs[1];
	
	double rRange = pow(A,2)*5.0; //using double instead of Float64
	//Float64 xfuzz = rRange * 0.002;
	//omitting a variable that only exists to avoid a multiply by 0.002 every sample:
	//modern computers would rather do a thousand multiplies than have extra memory
	//allocated that doesn't need to be. A side-note: for some styles of programming,
	//it's super valuable to allocate variables locally and only as needed, but
	//in audio code there can be a value in setting aside memory and never allocating
	//on the audio thread, lest we end up doing something that requires memory management.
	//Float64 rOffset = (rRange*0.4) + 1.0; //same: sometimes a variable is there
	//to provide a way of thinking about the problem
	double wet = B;
	
    while (--sampleFrames >= 0)
    {
		double inputSampleL = *in1;
		double inputSampleR = *in2;
		if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
		if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
		double drySampleL = inputSampleL;
		double drySampleR = inputSampleR;
		
		//for(int count = 9; count < 0; count--) {
		//	b[count+1] = b[count];
		//} //this is the code found to be wrong: it didn't evaluate ever, so a lot of the
		//intended effect never happened. Thing is, we can do it even more directly,
		//since it's such a tiny loop. Why even have a 'count'?
		bL[10] = bL[9]; bL[9] = bL[8]; bL[8] = bL[7]; bL[7] = bL[6];
		bL[6] = bL[5]; bL[5] = bL[4]; bL[4] = bL[3]; bL[3] = bL[2];
		bL[2] = bL[1]; bL[1] = bL[0]; bL[0] = inputSampleL;
		bR[10] = bR[9]; bR[9] = bR[8]; bR[8] = bR[7]; bR[7] = bR[6];
		bR[6] = bR[5]; bR[5] = bR[4]; bR[4] = bR[3]; bR[3] = bR[2];
		bR[2] = bR[1]; bR[1] = bR[0]; bR[0] = inputSampleR;
		
		//inputSample = rand() / (double)RAND_MAX; //this wasn't spotted: we don't use rand()
		//because on Linux it's so powerful a rand() that it can stall the audio thread.
		inputSampleL = (fpdL / (double)UINT32_MAX); //this won't stall the audio thread.
		inputSampleR = (fpdR / (double)UINT32_MAX); //this won't stall the audio thread.
		double rDepthL = (inputSampleL * rRange) + (rRange*0.4) + 1.0;
		double rDepthR = (inputSampleR * rRange) + (rRange*0.4) + 1.0;
		//the randomly fluctuating value: remember it's rand() now. I wouldn't do that
		//today. It's basically replaced the audio with only noise…
		inputSampleL *= (1.0-fabs(bL[0]-bL[1])) * rRange * 0.002;
		inputSampleR *= (1.0-fabs(bR[0]-bR[1])) * rRange * 0.002;
		//and then it's using audio slew to scale this, so the noise is QUIETER
		//if high frequency information in the AUDIO is real strong…
		if (fpFlip) {
			inputSampleL = -inputSampleL;
			inputSampleR = -inputSampleR;
		}
		fpFlip = !fpFlip;
		//and then we're oscillating the noise. Sign bit is just oscillating.
		//In this early plugin, that is not scaled to sample rate, either!
		//It is a factor of the actual digital processing and Nyquist frequency!
		
		double gainL = rDepthL;
		double gainR = rDepthR;
		for(int count = 0; count < 9; count++) {			
			if (gainL > 1.0) {fL[count] = 1.0; gainL -= 1.0;}
			else {fL[count] = gainL; gainL = 0.0;}
			fL[count] /= rDepthL;
			if (gainR > 1.0) {fR[count] = 1.0; gainR -= 1.0;}
			else {fR[count] = gainR; gainR = 0.0;}
			fR[count] /= rDepthR;
			//this is used later to produce things like filters where it would be integer
			//numbers of poles, but the remainder is used as a sort of dry/wet factor
			//to smooth the transition between number of stages.
			inputSampleL += (bL[count] * fL[count]);
			inputSampleR += (bR[count] * fR[count]);
			//so to finish it off we are taking the oscillating noise,
			//and we're adding a scaled amount of the CHAIN of recent samples,
			//but the depth of this averaging is tied to the same random value
			//that is currently in inputSample. So we started with audio in inputSample,
			//put it into b[] in a chain of recent samples, put noise in inputSample,
			//and then overlaid that with a flickering averaging of the original audio,
			//such that if the random values are low, you get more of the raw audio.
			//if the random values are high, the noise is louder/brighter (oscillating)
			//and the raw audio is more averagefiltered, suppressing its highs.
			//You could probably accomplish this in a more straightforward way :)
		}
		
		if (wet < 1.0) {
			inputSampleL = (inputSampleL * wet) + (drySampleL * (1.0-wet));
			inputSampleR = (inputSampleR * wet) + (drySampleR * (1.0-wet));
		}
		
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

void TapeDustFix::processDoubleReplacing(double **inputs, double **outputs, VstInt32 sampleFrames) 
{
    double* in1  =  inputs[0];
    double* in2  =  inputs[1];
    double* out1 = outputs[0];
    double* out2 = outputs[1];
	
	double rRange = pow(A,2)*5.0; //using double instead of Float64
	//Float64 xfuzz = rRange * 0.002;
	//omitting a variable that only exists to avoid a multiply by 0.002 every sample:
	//modern computers would rather do a thousand multiplies than have extra memory
	//allocated that doesn't need to be. A side-note: for some styles of programming,
	//it's super valuable to allocate variables locally and only as needed, but
	//in audio code there can be a value in setting aside memory and never allocating
	//on the audio thread, lest we end up doing something that requires memory management.
	//Float64 rOffset = (rRange*0.4) + 1.0; //same: sometimes a variable is there
	//to provide a way of thinking about the problem
	double wet = B;
	
    while (--sampleFrames >= 0)
    {
		double inputSampleL = *in1;
		double inputSampleR = *in2;
		if (fabs(inputSampleL)<1.18e-23) inputSampleL = fpdL * 1.18e-17;
		if (fabs(inputSampleR)<1.18e-23) inputSampleR = fpdR * 1.18e-17;
		double drySampleL = inputSampleL;
		double drySampleR = inputSampleR;
		
		//for(int count = 9; count < 0; count--) {
		//	b[count+1] = b[count];
		//} //this is the code found to be wrong: it didn't evaluate ever, so a lot of the
		//intended effect never happened. Thing is, we can do it even more directly,
		//since it's such a tiny loop. Why even have a 'count'?
		bL[10] = bL[9]; bL[9] = bL[8]; bL[8] = bL[7]; bL[7] = bL[6];
		bL[6] = bL[5]; bL[5] = bL[4]; bL[4] = bL[3]; bL[3] = bL[2];
		bL[2] = bL[1]; bL[1] = bL[0]; bL[0] = inputSampleL;
		bR[10] = bR[9]; bR[9] = bR[8]; bR[8] = bR[7]; bR[7] = bR[6];
		bR[6] = bR[5]; bR[5] = bR[4]; bR[4] = bR[3]; bR[3] = bR[2];
		bR[2] = bR[1]; bR[1] = bR[0]; bR[0] = inputSampleR;
		
		//inputSample = rand() / (double)RAND_MAX; //this wasn't spotted: we don't use rand()
		//because on Linux it's so powerful a rand() that it can stall the audio thread.
		inputSampleL = (fpdL / (double)UINT32_MAX); //this won't stall the audio thread.
		inputSampleR = (fpdR / (double)UINT32_MAX); //this won't stall the audio thread.
		double rDepthL = (inputSampleL * rRange) + (rRange*0.4) + 1.0;
		double rDepthR = (inputSampleR * rRange) + (rRange*0.4) + 1.0;
		//the randomly fluctuating value: remember it's rand() now. I wouldn't do that
		//today. It's basically replaced the audio with only noise…
		inputSampleL *= (1.0-fabs(bL[0]-bL[1])) * rRange * 0.002;
		inputSampleR *= (1.0-fabs(bR[0]-bR[1])) * rRange * 0.002;
		//and then it's using audio slew to scale this, so the noise is QUIETER
		//if high frequency information in the AUDIO is real strong…
		if (fpFlip) {
			inputSampleL = -inputSampleL;
			inputSampleR = -inputSampleR;
		}
		fpFlip = !fpFlip;
		//and then we're oscillating the noise. Sign bit is just oscillating.
		//In this early plugin, that is not scaled to sample rate, either!
		//It is a factor of the actual digital processing and Nyquist frequency!
		
		double gainL = rDepthL;
		double gainR = rDepthR;
		for(int count = 0; count < 9; count++) {			
			if (gainL > 1.0) {fL[count] = 1.0; gainL -= 1.0;}
			else {fL[count] = gainL; gainL = 0.0;}
			fL[count] /= rDepthL;
			if (gainR > 1.0) {fR[count] = 1.0; gainR -= 1.0;}
			else {fR[count] = gainR; gainR = 0.0;}
			fR[count] /= rDepthR;
			//this is used later to produce things like filters where it would be integer
			//numbers of poles, but the remainder is used as a sort of dry/wet factor
			//to smooth the transition between number of stages.
			inputSampleL += (bL[count] * fL[count]);
			inputSampleR += (bR[count] * fR[count]);
			//so to finish it off we are taking the oscillating noise,
			//and we're adding a scaled amount of the CHAIN of recent samples,
			//but the depth of this averaging is tied to the same random value
			//that is currently in inputSample. So we started with audio in inputSample,
			//put it into b[] in a chain of recent samples, put noise in inputSample,
			//and then overlaid that with a flickering averaging of the original audio,
			//such that if the random values are low, you get more of the raw audio.
			//if the random values are high, the noise is louder/brighter (oscillating)
			//and the raw audio is more averagefiltered, suppressing its highs.
			//You could probably accomplish this in a more straightforward way :)
		}
		
		if (wet < 1.0) {
			inputSampleL = (inputSampleL * wet) + (drySampleL * (1.0-wet));
			inputSampleR = (inputSampleR * wet) + (drySampleR * (1.0-wet));
		}
		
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
