#pragma once
#include <cmath>
#include <cstring>

inline long rMAP[1000000][2];
inline const double RMAP_DIGITS = 100000.0;
inline double *star_r = nullptr;

inline long trunc10[1000000];
inline long trunc100[1000000];
inline long trunc1000[1000000];
inline long trunc10000[1000000];
inline long trunc100000[1000000];

inline void rmapInitTables() {
	static bool done = false;
	if (done) return;
	for (long k = 0; k <= 999999; k++) {
		trunc10[k]     = k - k % 10L;
		trunc100[k]    = k - k % 100L;
		trunc1000[k]   = k - k % 1000L;
		trunc10000[k]  = k - k % 10000L;
		trunc100000[k] = k - k % 100000L;
	}
	done = true;
}

inline long binarysearch_orig(long kmin, long kmax, double r) {
	while (kmax != kmin) {
		long ktry = (kmin + kmax + 1) >> 1;
		if (star_r[ktry] < r) kmin = ktry;
		else                  kmax = ktry - 1;
	}
	return kmin;
}

inline void rmap_closest(double r, long *kmin, long *kmax, long kminDefault, long kmaxDefault) {
	long key = floor(r * RMAP_DIGITS);
	if (key > 999999) {
		if (rMAP[999999][0] != -1) {
			*kmin = rMAP[999999][0];
			*kmax = rMAP[999999][1];
			return;
		}
		*kmin = kminDefault + 1;
		*kmax = kmaxDefault;
		return;
	}

	key -= key % 10L;
	if (rMAP[key][0] > 0) { *kmin = rMAP[key][0]; *kmax = rMAP[key][1]; return; }
	if (key != 0) {
		key -= key % 100L;
		if (rMAP[key][0] > 0) { *kmin = rMAP[key][0]; *kmax = rMAP[key][1]; return; }
		if (key != 0) {
			key -= key % 1000L;
			if (rMAP[key][0] > 0) { *kmin = rMAP[key][0]; *kmax = rMAP[key][1]; return; }
			if (key != 0) {
				key -= key % 10000L;
				if (rMAP[key][0] > 0) { *kmin = rMAP[key][0]; *kmax = rMAP[key][1]; return; }
				if (key != 0) {
					key -= key % 100000L;
					if (rMAP[key][0] > 0) { *kmin = rMAP[key][0]; *kmax = rMAP[key][1]; return; }
					if (key != 0) {
						key -= key % 1000000L;
						if (rMAP[key][0] > 0) { *kmin = rMAP[key][0]; *kmax = rMAP[key][1]; return; }
					}
				}
			}
		}
	}

	// higher boundary
	key = r * RMAP_DIGITS;
	if (key % 10 == 9) {
		if (key > 999999) key = 999999;
		key += 1;
		long digits = 10;
		for (int i = 0; i < 6; ++i) {
			key -= key % digits;
			if (rMAP[key][0] > 0) { *kmin = rMAP[key][0]; *kmax = rMAP[key][1]; return; }
			if (key == 0) break;
			digits *= 10;
		}
	}

	*kmin = kminDefault + 1;
	*kmax = kmaxDefault;
}

inline void rmap_touch(long key, int k) {
	if (rMAP[key][0] == -1 || k < rMAP[key][0]) rMAP[key][0] = k;
	if (rMAP[key][1] == -1 || k > rMAP[key][1]) rMAP[key][1] = k;
}

inline void rmapBuild(int n) {
	memset(rMAP, -1, sizeof rMAP);
	for (int k = 1; k <= n; k++) {
		long key = star_r[k] * RMAP_DIGITS;

		if (key > 999999) {
			rmap_touch(999999, k);
			continue;
		}

		// lower boundary
		long digits = 1;
		for (int i = 0; i < 6; ++i) {
			key -= key % digits;
			rmap_touch(key, k);
			if (key == 0) break;
			digits *= 10;
		}

		// higher boundary
		key = (long)(star_r[k] * RMAP_DIGITS) + 1;
		if (key > 999999) continue;
		digits = 1;
		for (int i = 0; i < 6; ++i) {
			key -= key % digits;
			rmap_touch(key, k);
			if (key == 0) break;
			digits *= 10;
		}
	}
}

inline void rmapBuildNoModulo(int n) {
	static const long *const T[5] = {trunc10, trunc100, trunc1000, trunc10000, trunc100000};
	memset(rMAP, -1, sizeof rMAP);
	for (int k = 1; k <= n; k++) {
		long base = star_r[k] * RMAP_DIGITS;

		if (base > 999999) {
			rmap_touch(999999, k);
			continue;
		}

		for (int pass = 0; pass < 2; ++pass) {
			long key = base + pass;
			if (key > 999999) break;
			rmap_touch(key, k);
			for (int t = 0; t < 5 && key != 0; ++t) {
				key = T[t][key];
				rmap_touch(key, k);
			}
		}
	}
}
