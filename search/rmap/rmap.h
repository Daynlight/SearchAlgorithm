#pragma once
#include <cmath>



long rMAP[1000000][2];
const double RMAP_DIGITS = 100000.0; // 9 digits
inline double *star_r = nullptr;                 // sorted values, 1-based: star_r[1..n]



inline long binarysearch_orig(long kmin, long kmax, double r){
	long ktry, kminOrig;

	while (kmax!=kmin) {
		ktry = (kmin+kmax+1)>>1;///2;
		if (star_r[ktry]<r)
			kmin = ktry;
		else
			kmax = ktry-1;
//		kmin = star_r[ktry]<r ? ktry : kmin;
//		kmax = star_r[ktry]<r ? kmax : ktry-1;
	} ;

	return kmin;
}



inline void rmap_closest(double r, long *kmin, long *kmax, long kminDefault, long kmaxDefault) {
	//#ifdef RMAP_VALIDATE
	//	if (rmapOK == -1) {
	//		rmap_reset();
	//		rmapOK = 0;
	//	}
	//#endif

	// testing cache
	long key = floor(r * RMAP_DIGITS);
	if (key > 999999) {
		if (rMAP[999999][0] != -1) {
			*kmin = rMAP[999999][0];
			*kmax = rMAP[999999][1];
#ifdef RMAP_VALIDATE
			rmapL1++;
#endif
			return;
		}
		if (rMAP[999999][0] == -1 || r > 100000.0) {
			*kmin = kminDefault + 1;
			*kmax = kmaxDefault;
			return;
		}
		key = 999999;
	}

	// lower boundary
//    long digits = 10;
//	for (int i = 0; i < 6; ++i) {
//		key -= key % digits;
//		if (rMAP[key][0] > 0) {
//			// hit
//			*kmin = rMAP[key][0];
//			*kmax = rMAP[key][1];
//			return;
//		}
//		if (key == 0)
//			break;
//		digits *= 10;
//	}

	// 1
	key -= key % 10L;
	if (rMAP[key][0] > 0) {
		// hit
		*kmin = rMAP[key][0];
		*kmax = rMAP[key][1];
#ifdef RMAP_VALIDATE
		rmapL1++;
#endif
		return;
	}
	if (key != 0) {
		// 2
		key -= key % 100L;
		if (rMAP[key][0] > 0) {
			// hit
			*kmin = rMAP[key][0];
			*kmax = rMAP[key][1];
#ifdef RMAP_VALIDATE
			rmapL2++;
#endif
			return;
		}
		if (key != 0) {
			// 3
			key -= key % 1000L;
			if (rMAP[key][0] > 0) {
				// hit
				*kmin = rMAP[key][0];
				*kmax = rMAP[key][1];
#ifdef RMAP_VALIDATE
				rmapL3++;
#endif
				return;
			}
			if (key != 0) {
				// 4
				key -= key % 10000L;
				if (rMAP[key][0] > 0) {
					// hit
					*kmin = rMAP[key][0];
					*kmax = rMAP[key][1];
#ifdef RMAP_VALIDATE
					rmapLX++;
#endif
					return;
				}
				if (key != 0) {
					// 5
					key -= key % 100000L;
					if (rMAP[key][0] > 0) {
						// hit
						*kmin = rMAP[key][0];
						*kmax = rMAP[key][1];
#ifdef RMAP_VALIDATE
					rmapLX++;
#endif
						return;
					}
					if (key != 0) {
						// 6
						key -= key % 1000000L;
						if (rMAP[key][0] > 0) {
							// hit
							*kmin = rMAP[key][0];
							*kmax = rMAP[key][1];
#ifdef RMAP_VALIDATE
					rmapLX++;
#endif
							return;
						}
					}
				}
			}
		}
	}


	// higher boundary
	key = r * RMAP_DIGITS;
	if (key % 10 == 9) {
		if (key > 999999)
			key = 999999;
		key += 1;
		long digits = 10;
		for (int i = 0; i < 6; ++i) {
			key -= key % digits;
			if (rMAP[key][0] > 0) {
				// hit
				*kmin = rMAP[key][0];
				*kmax = rMAP[key][1];
				return;
			}
			if (key == 0)
				break;
			digits *= 10;
		}
	}

	*kmin = kminDefault + 1;
	*kmax = kmaxDefault;
}



inline void rmapBuild(int n) {
	for (int i=1; i<=999999; i++)
		rMAP[i][0] = rMAP[i][1] = -1;
	for (int k = 1; k <= n; k++) {
		long key = star_r[k] * RMAP_DIGITS;

		if (key > 999999) {
			key = 999999;
			if (rMAP[key][0] == -1 || k < rMAP[key][0])
				rMAP[key][0] = k;
			if (rMAP[key][1] == -1 || k > rMAP[key][1])
				rMAP[key][1] = k;
			continue;
		}

		// lower boundary
		long digits = 1;
		for (int i = 0; i < 6; ++i) {
			key -= key % digits;

			if (rMAP[key][0] == -1 || k < rMAP[key][0])
				rMAP[key][0] = k;
			if (rMAP[key][1] == -1 || k > rMAP[key][1])
				rMAP[key][1] = k;

			if (key == 0)
				break;

			digits *= 10;
		}

		// higher boundary
		key = star_r[k] * RMAP_DIGITS;
		key += 1;
		digits = 1;
		for (int i = 0; i < 6; ++i) {
			key -= key % digits;

			if (rMAP[key][0] == -1 || k < rMAP[key][0])
				rMAP[key][0] = k;
			if (rMAP[key][1] == -1 || k > rMAP[key][1])
				rMAP[key][1] = k;

			if (key == 0)
				break;

			digits *= 10;
		}
	}
}


