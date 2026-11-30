#include <stdio.h>
#include <math.h>

#include "../base.h"
#include "../profile.h"
#include "../random.h"

#include "../profile.cpp"
#include "../random.cpp"

typedef struct DoubleSample { F64 X1; F64 X2; } DoubleSample;

internal DoubleSample
BoxMuller(rng *R)
{
	F64 Theta = 2*PI*RandomUniform(R);	
	F64 r = sqrt(-2*log1p(-RandomUniform(R)));
	return { r*cos(Theta), r*sin(Theta) };
}

internal DoubleSample
PolarMethod(rng *R)
{
	F64 U, V, r;
	do {
		U = 2*RandomUniform(R) - 1.0;
		V = 2*RandomUniform(R) - 1.0;
		r = U*U + V*V;
	} while (r >= 1.0 || r == 0.0);
	F64 S = sqrt(-2*log(r)/r);
	return { U*S, V*S };
}

internal F64
InverseCDF(rng *R)
{
	return -log1p(-RandomUniform(R));
}


I32
main()
{
	rng Rng = {};
	RandomSeed(&Rng, 1337, 0);

	#define Warmup   1000
	#define NBatches 1000
	#define NSamples 10000
	GetTSCCalibration();

	profile_stats ZigNorProfile = {};
	{
		volatile F64 x;
		for (I32 J = 0; J < Warmup; ++J) {
			x = RandomNormal(&Rng);
		}

		for (I32 B = 0; B < NBatches; ++B) {
			U64 Start = ReadTSC();
			for (I32 J = 0; J < NSamples; ++J) {
				x = RandomNormal(&Rng);
			}
			U64 Elapsed = ReadTSC() - Start;
			IncrementStats(&ZigNorProfile, Elapsed);
		}
	}

	profile_stats ZigExpProfile = {};
	{
		volatile F64 x;
		for (I32 J = 0; J < Warmup; ++J) {
			x = RandomExponential(&Rng);
		}

		for (I32 B = 0; B < NBatches; ++B) {
			U64 Start = ReadTSC();
			for (I32 J = 0; J < NSamples; ++J) {
				x = RandomExponential(&Rng);
			}
			U64 Elapsed = ReadTSC() - Start;
			IncrementStats(&ZigExpProfile, Elapsed);
		}
	}

	profile_stats BoxMullerProfile = {};
	{
		volatile DoubleSample x;
		for (I32 J = 0; J < Warmup; ++J) {
			DoubleSample Sample = BoxMuller(&Rng);
			x.X1 = Sample.X1;
			x.X2 = Sample.X2;
		}

		for (I32 B = 0; B < NBatches; ++B) {
			U64 Start = ReadTSC();
			for (I32 J = 0; J < NSamples; J+=2) { // Generate double sample
				DoubleSample Sample = BoxMuller(&Rng);
				x.X1 = Sample.X1;
				x.X2 = Sample.X2;
			}
			U64 Elapsed = ReadTSC() - Start;
			IncrementStats(&BoxMullerProfile, Elapsed);
		}
	}

	profile_stats PolarMethodProfile = {};
	{
		volatile DoubleSample x;
		for (I32 J = 0; J < Warmup; ++J) {
			DoubleSample Sample = PolarMethod(&Rng);
			x.X1 = Sample.X1;
			x.X2 = Sample.X2;
		}

		for (I32 B = 0; B < NBatches; ++B) {
			U64 Start = ReadTSC();
			for (I32 J = 0; J < NSamples; J+=2) { // Generate double sample
				DoubleSample Sample = PolarMethod(&Rng);
				x.X1 = Sample.X1;
				x.X2 = Sample.X2;
			}
			U64 Elapsed = ReadTSC() - Start;
			IncrementStats(&PolarMethodProfile, Elapsed);
		}
	}

	profile_stats InverseCDFProfile = {};
	{
		volatile F64 x;
		for (I32 J = 0; J < Warmup; ++J) {
			x = InverseCDF(&Rng);
		}

		for (I32 B = 0; B < NBatches; ++B) {
			U64 Start = ReadTSC();
			for (I32 J = 0; J < NSamples; ++J) {
				x = InverseCDF(&Rng);
			}
			U64 Elapsed = ReadTSC() - Start;
			IncrementStats(&InverseCDFProfile, Elapsed);
		}
	}

	printf("RandomNormal Throughput : %.2f ± %.2f ns / Sample\n",
		TSCToWall(ZigNorProfile.AvgTicks, TimeUnit_Ns)/NSamples,
		TSCToWall(ZigNorProfile.StdTicks, TimeUnit_Ns)/NSamples);

	printf("RandomExponential Throughput : %.2f ± %.2f ns / Sample\n",
		TSCToWall(ZigExpProfile.AvgTicks, TimeUnit_Ns)/NSamples,
		TSCToWall(ZigExpProfile.StdTicks, TimeUnit_Ns)/NSamples);

	printf("BoxMuller Throughput : %.2f ± %.2f ns / Sample\n",
		TSCToWall(BoxMullerProfile.AvgTicks, TimeUnit_Ns)/NSamples,
		TSCToWall(BoxMullerProfile.StdTicks, TimeUnit_Ns)/NSamples);

	printf("PolarMethod Throughput : %.2f ± %.2f ns / Sample\n",
		TSCToWall(PolarMethodProfile.AvgTicks, TimeUnit_Ns)/NSamples,
		TSCToWall(PolarMethodProfile.StdTicks, TimeUnit_Ns)/NSamples);

	printf("InverseCDF Throughput : %.2f ± %.2f ns / Sample\n",
		TSCToWall(InverseCDFProfile.AvgTicks, TimeUnit_Ns)/NSamples,
		TSCToWall(InverseCDFProfile.StdTicks, TimeUnit_Ns)/NSamples);
}
