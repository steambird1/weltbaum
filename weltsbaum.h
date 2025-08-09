#define WB_ON_64BIT

#include <cstdio>
#include <stdarg.h>
#include <time.h>
#include <cassert>

#ifndef _WELTSBAUM_
#define _WELTSBAUM_

#define WB_SYSTEM_VER_NUM 5000800L
#define WB_SYSTEM_VER 202508L

#define wb_null			nullptr
#define wb_updiv(x,y)	((x/y) + ((x%y) ? 1 : 0))
#define wb_nil			{ }

#ifdef __cplusplus
#if __cplusplus > 201400L
// Cancel the use of register keyword:
#define register
#endif /* __cplusplus > 201400L */ 
#endif /* __cplusplus */

typedef void			*wbany_pt;
typedef void			*wbint_pt			(void);

typedef long long		wbloc_t;

#if defined(WB_ON_64BIT)
typedef long long		wbdata_t, *wbdata_pt, **wbdata_ppt;
typedef long long		wbaddr_t, wbsize_t, *wbaddr_pt, *wbsize_pt;

typedef long long		wbtime_t;
#else
typedef int				wbdata_t, *wbdata_pt, **wbdata_ppt;
typedef int				wbaddr_t, wbsize_t, *wbaddr_pt, *wbsize_pt;

typedef int				wbtime_t;
#endif

typedef int				wbsignal_t, wberr_t, wbperm_t; 
typedef int				wbcategory_t;
typedef char			wbchar_t, *wbchar_pt;
typedef char			wbhook_t;

// Usually, the reserved pointers point to Weltsbaum node it refers to.

typedef struct {
	wbchar_pt			data;
	wbsize_t			len;
} wbstr_t, *wbstr_pt;

typedef struct {
	wbint_pt			reset;
	wbint_pt			undefi;
	wbint_pt			soft;
	wbint_pt			pabort;
	wbint_pt			dabort;
	wbint_pt			irq;
	wbint_pt			fiq;
} wbintvct_t, *wbintvct_pt;

typedef struct {
	wbdata_t			symbol;
	wbdata_pt			ident;
	wbperm_t			perm;
	wbperm_t			state; 
	wbdata_t			alloc_size;				// Total allocation size
	wbdata_pt			alloc_data;				// Storing pointers to all subblocks
	wbloc_t				location;
	wbintvct_t			vect;
	wbany_pt			resv;
} wbuser_t, *wbuser_pt;

typedef struct {
	wbdata_pt			content;
	wbsize_t			len;
	wbsize_t			refcount;
} wbsubdata_t, *wbsubdata_pt;

typedef struct 			wbnode_t;
typedef struct 			wbdes_t;
typedef struct			wbnode_t		*wbnode_pt;
typedef struct			wbdes_t			*wbdes_pt;

struct wbnode_t {
	wbnode_pt			father;
	wbcategory_t		category;
	wbany_pt			object;
	wbdes_pt			descendant;
};

struct wbdes_t {
	wbnode_pt			node;
	wbdes_pt			next;
};

typedef struct {
	wbnode_pt			node;
	wbuser_pt			owner;
	wbperm_t			perm;
	wbany_pt			resv;
} wbhandle_t, *wbhandle_pt;

typedef struct			wbnamelist_t;
typedef struct			wbnamelist_t	*wbnamelist_pt;

struct wbnamelist_t {
	wbuser_pt			part;
	wbnamelist_pt		next;
};

/*
Event-related structures:

wb_exxx			- 'data'.
wb_rxxx			- 'result'.

Both of them must be recorded in document tree.
*/
typedef struct {
	wbnamelist_pt		participant;
	wbtime_t			begin;
	wbtime_t			end;
	wbcategory_t		event_type;
	wbany_pt			data;
	wbany_pt			result;
	wbany_pt			resv;
} wbstory_t, *wbstory_pt, wbevent_t, *wbevent_pt, wbhistory_t, *wbhistory_pt;

typedef struct {
	wbuser_pt			created_user;
	wbany_pt			resv;
} wb_ecreateuser_t, *wb_ecreateuser_pt;

typedef struct {
	wbuser_pt			deleted_user;
	bool				complete;
	bool				unalloc;
	wbany_pt			resv;
} wb_edeluser_t, *wb_edeluser_pt;

typedef struct {
	wbtime_t			origin;
	wbtime_t			current_offset;
	wbnamelist_pt		target;
	wbcategory_t		filler;
	wbany_pt			resv;
} wb_etimeop_t, *wb_etimeop_pt;

typedef struct {
	wbdata_t			location;
	wbany_pt			placement;
	wbsize_t			size;
	wbcategory_t		method;
	wbany_pt			resv;
} wb_espaceop_t, *wb_espaceop_pt;

typedef struct			wb_elogicop_t;
typedef struct			wb_elogicop_t	*wb_elogicop_pt;

struct wb_elogicop_t {
	wbany_pt			event_pt;
	wb_elogicop_pt		next;
};

typedef wbsignal_t		wb_rcreateuser_t, *wb_rcreateuser_pt;
typedef wbsize_t		wb_rdeluser_t, *wb_rdeluser_pt;
typedef wbsize_t		wb_rtimeop_t, *wb_rtimeop_pt;
typedef wbhandle_t		wb_rspaceop_t, *wb_rspaceop_pt;

typedef struct {
	wbsignal_t			result;
	wbsize_t			size;
} wb_rlogicop_t, *wb_rlogicop_pt;

// In accordance with the actual condition.
constexpr wbsize_t		allocsize				= 6800000;
constexpr wbsize_t		wb_allowsize			= 6480000;

constexpr wbsize_t		wb_maxsize				= wb_allowsize << 1;
constexpr wbaddr_t		wb_allowhead			= 10000;
constexpr wbaddr_t		wb_rootat				= 128;
constexpr wbaddr_t		wb_himmels				= 184;
constexpr wbsize_t		wb_headsize				= 4;
constexpr wbsize_t		wb_smooth_size			= 16;

constexpr wbsignal_t	wb_fixed_gverif			= 704;
constexpr wbsignal_t	wb_fixed_gmask			= 960;

constexpr wbsignal_t	wb_unallocated			= 0;
constexpr wbsignal_t	wb_allocated			= 1;
constexpr wbsignal_t	wb_locked				= -1;				// Including locker
constexpr wbsignal_t	wb_end					= (1<<30);
constexpr wbsignal_t	wb_taboo				= 8;
constexpr wbsignal_t	wb_mem_init_state		= 0;

constexpr wberr_t		wb_eok					= 0;
constexpr wberr_t		wb_einsm				= 1;				// Insufficient memory
constexpr wberr_t		wb_eperm				= 2;				// No permission
constexpr wberr_t		wb_ecrpt				= 3;				// Data corruption
constexpr wberr_t		wb_earg					= 4;				// Bad arguments
constexpr wberr_t		wb_eperms				= 5;
constexpr wbsignal_t	wb_fail_ret				= 0;

constexpr wbsignal_t	wb_unloaded				= 0;
constexpr wbsignal_t	wb_loaded				= 1;
constexpr wbsignal_t	wb_mem_loaded			= 2;
constexpr wbsignal_t	wb_tree_loaded			= 4;

constexpr wbperm_t		wb_unknown				= 0;
constexpr wbperm_t		wb_ovrd					= (~1);
constexpr wbperm_t		wb_archon				= (1<<28);
constexpr wbperm_t		wb_admin				= (1<<29) + wb_archon;
constexpr wbperm_t		wb_reisender			= (1<<30) + wb_admin;
constexpr wbperm_t		wb_reserved				= (1<<31) + wb_reisender;
constexpr wbperm_t		wb_archon_s				= (1<<28);
constexpr wbperm_t		wb_admin_s				= (1<<29);
constexpr wbperm_t		wb_reisender_s			= (1<<30);
constexpr wbperm_t		wb_reserved_s			= (1<<31);
constexpr wbperm_t		wb_abyss				= (1<<17);
constexpr wbperm_t		wb_space				= (1<<13);
constexpr wbperm_t		wb_time					= (1<<12);
constexpr wbperm_t		wb_construct			= (1<<11);
constexpr wbperm_t		wb_destruct				= (1<<10);
constexpr wbperm_t		wb_monds_vision			= (1<<16);
constexpr wbperm_t		wb_vision				= (1<<15);
constexpr wbperm_t		wb_temporary			= (1<<12);

// Also used for locations:
constexpr wbperm_t		wb_anemo				= (1<<0);			// Mondstadt
constexpr wbperm_t		wb_geo					= (1<<1);			// Liyue
constexpr wbperm_t		wb_electro				= (1<<2);			// Inazuma
constexpr wbperm_t		wb_dendro				= (1<<3);			// Sumeru
constexpr wbperm_t		wb_hydro				= (1<<4);			// Fountaine
constexpr wbperm_t		wb_pyro					= (1<<5);			// Natlan
constexpr wbperm_t		wb_cyro					= (1<<6);
constexpr wbperm_t		wb_virtual				= (1<<7);

constexpr wbaddr_t		wb_himmel_g				= 3;
constexpr wbaddr_t		wb_reisender_g			= 5;
constexpr wbaddr_t		wb_skirk_g				= 6;
constexpr wbaddr_t		wb_kr_g					= 9;
constexpr wbaddr_t		wb_gcreate				= 257;
constexpr wbaddr_t		wb_gdel					= 258;
constexpr wbaddr_t		wb_gspace				= 259;
constexpr wbaddr_t		wb_gtime				= 260;
constexpr wbaddr_t		wb_gey					= 385;				// Ley Line
constexpr wbaddr_t		wb_auxiliary_g			= 386;

// _c: Necessary permissions
// _o: Optional permissions
constexpr wbperm_t		wb_adduser_c			= wb_admin | wb_construct;
constexpr wbperm_t		wb_adduser_o			= wb_ovrd;
constexpr wbperm_t		wb_deluser_c			= wb_archon | wb_destruct;
constexpr wbperm_t		wb_deluser_o			= wb_admin_s | wb_pyro;
constexpr wbperm_t		wb_time_c				= wb_archon | wb_time;
constexpr wbperm_t		wb_time_o				= wb_admin_s | wb_anemo;
constexpr wbperm_t		wb_space_c				= wb_archon | wb_space;
constexpr wbperm_t		wb_space_o				= wb_admin_s | wb_geo;
constexpr wbperm_t		wb_read_c				= 0;
constexpr wbperm_t		wb_read_o				= wb_ovrd;
constexpr wbperm_t		wb_write_c				= 0;
constexpr wbperm_t		wb_write_o				= wb_ovrd;
constexpr wbperm_t		wb_readall_c			= wb_archon;
constexpr wbperm_t		wb_readall_o			= wb_ovrd;
constexpr wbperm_t		wb_writeall_c			= wb_archon;
constexpr wbperm_t		wb_writeall_o			= wb_admin_s | wb_dendro;
constexpr wbperm_t		wb_archon_c				= 0;
constexpr wbperm_t		wb_archon_o				= wb_reserved;

constexpr wbperm_t		wb_handle_normal		= 0;
constexpr wbperm_t		wb_handle_linkable		= 1;
constexpr wbperm_t		wb_handle_unlinkable	= 2;
constexpr wbperm_t		wb_handle_flinkable		= 1+4;

constexpr wbcategory_t	wb_sysroot				= 1;
constexpr wbcategory_t	wb_catroot				= 2;
constexpr wbcategory_t	wb_cat_event			= 4;
constexpr wbcategory_t	wb_cat_user				= 8;
constexpr wbcategory_t	wb_cat_data				= 16;
constexpr wbcategory_t	wb_cat_datablock		= 16+32;
constexpr wbcategory_t	wb_cat_dataptr			= 16+64;

constexpr wbcategory_t	wb_ecat_createuser		= 1;
constexpr wbcategory_t	wb_ecat_deluser			= 2;

#define wb_checkperm(current, oper) (((current & (oper##_c)) == (oper##_c)) && (current & (oper##_o)))

constexpr wbsize_t		wb_reserved_alloc		= 65536;
constexpr wbsize_t		wb_reisender_alloc		= 65536;
constexpr wbsize_t		wb_admin_alloc			= 65536;
constexpr wbsize_t		wb_archon_alloc			= 32768;
constexpr wbsize_t		wb_special_alloc		= 32768;		// Rhindottir needs this, only she knows why.
constexpr wbsize_t		wb_normal_alloc			= 16384;

constexpr wbsize_t		wb_subkdg_size			= 1024*1024;
constexpr wbsize_t		wb_consthead_size		= 512;

// Hash1 is used to locate objects.
constexpr wbdata_t		wb_hash1_const1			= 25129;
constexpr wbdata_t		wb_hash1_const2			= 166343;
constexpr wbdata_t		wb_hash1_const3			= 5000000;
// Hash2 will be added by 1 to ensure that no zero.
constexpr wbdata_t		wb_hash2_const1			= 105315;
constexpr wbdata_t		wb_hash2_const2			= 9129;
constexpr wbdata_t		wb_hash2_const3			= 540900427;

constexpr wbsize_t		wb_hashsize				= wb_hash1_const3;

#define wb_failed(code)		do { wb_report_state(code); return wb_fail_ret; } while (false)
#define wb_failed_noret(code)		do { wb_report_state(code); } while (false)

wbnode_pt wb_const_heads[wb_consthead_size];

void wb_tree_init();

#ifndef WB_HIMMELS
#define wb_hook(hooktype)	
#define wb_kernel			
#define wb_out				printf
#define wb_interface		
#define wb_often			 
#define wb_seldom			
#define wb_log(...)			fprintf(stderr, __VA_ARGS__)
wberr_t wb_lasterr;
wbsignal_t wb_loadstate;
wbdata_t data[allocsize] = {};
wbdata_pt hashed[wb_hashsize] = {};
wbnode_pt wb_root;

wbtime_t wb_system_time() {
	return (wbtime_t)time(NULL);
}
wbdata_pt wb_decode_address(wbaddr_t vaddr) {
	return (data + vaddr);
}
wbaddr_t wb_encode_address(wbdata_pt wbaddr) {
	return (wbaddr - data);
}
void wb_process_event(wbstory_pt staddr) wb_nil;
void wb_prepare_handle(wbhandle_pt hd, wbany_pt resv) wb_nil;

wbuser_t super_admin = { 0, wb_null, (~1), (~1), 0, wb_null, (~1), { }, wb_null };

wbuser_pt wb_current_user() {
	return &super_admin;
}
#ifndef WB_SCHUTZ_ASSERT
#define wb_assert			assert
#else
void wb_assert(bool expr) {
	assert(expr);
} 
#endif /* WB_SCHUTZ_ASSERT */
wbdata_ppt wb_get_hashed(wbdata_t hash) {
	wb_assert(hash >= 0 && hash < wb_hashsize);
	return hashed + hash;
}
void wb_report_state(wberr_t state) {
	wb_lasterr = state;
}

void wb_mem_init() {
	wbdata_pt initpt = wb_decode_address(wb_allowhead);
	initpt[0] = wb_allowsize;
	initpt[1] = wb_system_time();
	initpt[2] = 0;
	initpt[3] = wb_mem_init_state | wb_fixed_gverif;
	wbdata_pt endept = wb_decode_address(wb_allowhead) + wb_headsize + wb_allowsize;
	endept[0] = wb_allowsize;
	endept[1] = wb_system_time();
	endept[2] = 0;
	endept[3] = wb_mem_init_state | wb_end | wb_fixed_gverif;
}
#else

#include <wb/wb-himmel.h>

#define wb_hook(hooktype)	__attribute__(hook(hooktype))
#define wb_kernel			__attribute__(kernel)
#define wb_interface		__attribute__(interface)
#define wb_out				hprintf
#define wb_often			__attribute__(often)
#define wb_seldom			__attribute__(seldom)
#define wb_log(...)			hfprintf(stderr, __VA_ARGS__)
extern wberr_t wb_lasterr;
extern wbsignal_t wb_loadstate;
wbtime_t wb_system_time();
wbdata_pt wb_decode_address(wbaddr_t vaddr);
wbaddr_t wb_encode_address(wbdata_pt wbaddr);
void wb_process_event(wbstory_pt staddr);
void wb_prepare_handle(wbhandle_pt hd, wbany_pt resv);
wbuser_pt wb_current_user();
#ifndef WB_SCHUTZ_ASSERT
#define wb_assert			assert
#else
void wb_assert(bool expr);
#endif /* WB_SCHUTZ_ASSERT */
wbdata_ppt wb_get_hashed(wbdata_t hash);
void wb_report_state(wberr_t state);

#ifdef WB_HIMMEL_SINGLE_DATA
extern wbdata_t data[allocsize];
#else
wbdata_t *data = wb_null;			// Not available
#endif /* WB_HIMMEL_SINGLE_DATA */
void wb_mem_init();
#endif /* WB_HIMMELS */

/*
 Memory allocation model:
 
 |-------------------------------| 32 bit: Current block size
 |-------------------------------| 32 bit: Current block assignment time
 |-------------------------------| 32 bit: Compulsory condition for the memory to be read
 |-------------------------------| 32 bit: M Reservation (lowest bit: allocated)
 
Size does NOT include header & footer itself.
*/

bool wb_test_memory_safe() {
	wbdata_pt initpt = wb_decode_address(wb_allowhead);			// Always at the header 
	wbdata_pt barrier = initpt + wb_headsize + wb_allowsize;	// Pointing at the ending header

	while (initpt < barrier) {
		if (!((initpt[3] & wb_fixed_gmask) == wb_fixed_gverif)) {
			return false;
		}
		wbsize_t itsz = initpt[0];
		initpt += itsz + wb_headsize;
		if (!((initpt[3] & wb_fixed_gmask) == wb_fixed_gverif)) {
			return false;
		}
		if (initpt[0] != itsz) {
			return false;
		}
		initpt += wb_headsize;
	}
	return true;
}

void wb_test_memory() {
	wb_assert(wb_test_memory_safe());
}

wbsize_t wb_alloced_mem = 0;

// We don't need speed for allocation. Der Himmel can fall asleep for so long a time,
// such time is not cared about:
wbany_pt wb_alloc(wbsize_t request) {
	// Clean all blocks in the way
	wbdata_pt initpt = wb_decode_address(wb_allowhead);			// Always at the header 
	wbdata_pt barrier = initpt + wb_headsize + wb_allowsize;	// Pointing at the ending header
	wbsize_t found_fit_sizes = wb_maxsize;
	wbdata_pt found_best_fit = wb_null, found_best_end = wb_null;// Start blocks
	
	while (initpt < barrier) {
		wb_assert((initpt[3] & wb_fixed_gmask) == wb_fixed_gverif);
		if (!(initpt[3] & wb_allocated)) {
			wbdata_pt startpt = initpt;
			while (initpt < barrier && (!(initpt[3] & wb_allocated))) {
				wbdata_pt nahe = initpt + initpt[0] + wb_headsize + wb_headsize;// Pointing at the head of next block
				initpt = nahe;
			}
			initpt -= wb_headsize;								// Pointing at the head of current ending symboller
			startpt[0] = initpt[0] = (initpt - startpt - wb_headsize);
			wb_assert(startpt[0] >= 0);
			initpt += wb_headsize;								// Pointing at the head of the currently-unused block
			if (startpt[0] >= request) {
				if (startpt[0] < found_fit_sizes) {
					found_fit_sizes = startpt[0];
					found_best_fit = startpt;
					found_best_end = initpt - wb_headsize;
				}
			}
		} else {
			initpt += initpt[0] + wb_headsize + wb_headsize;	// Ending of the block as well!
		}
	}

	if (found_best_fit == wb_null) {
		wb_failed_noret(wb_einsm);
		return wb_null;
	}
	
	wbsize_t actual_alloc = request;
	bool has_additional = true;
	wb_alloced_mem += actual_alloc;
	if (found_fit_sizes <= request + wb_smooth_size) {
		actual_alloc = found_fit_sizes;
		has_additional = false;
	}
	
	// Don't forget for new space (USE POINTS DIRECTLY TO EVALUATE):
	found_best_fit[0] = actual_alloc;
	found_best_fit[1] = wb_system_time();
	found_best_fit[2] = 0;
	found_best_fit[3] = wb_allocated | wb_fixed_gverif;
	
	// This looks strange. The ending point was working normally
	// even if it was actually pointed to somewhere wrong, if in the former branch.
	if (has_additional) {
		wbdata_pt extra_end = found_best_fit + wb_headsize + actual_alloc;
		for (register int i = 0; i < 4; i++) extra_end[i] = found_best_fit[i];
		extra_end[3] |= wb_end;
		wbdata_pt extra_init = found_best_fit + (wb_headsize << 1) + actual_alloc;
		extra_init[0] = found_best_end - extra_init - wb_headsize;
		extra_init[1] = -wb_system_time();
		extra_init[2] = 0;
		extra_init[3] = wb_unallocated | wb_fixed_gverif;
		for (register int i = 0; i < 4; i++) found_best_end[i] = extra_init[i];
		found_best_end[3] |= wb_end;
	} else {
		for (register int i = 0; i < 4; i++) found_best_end[i] = found_best_fit[i];
		found_best_end[3] |= wb_end;
	}

#ifdef WB_TEST_ON_ALLOC
	wb_test_memory();
#endif

	wbdata_pt rets = found_best_fit + wb_headsize;

#ifndef WB_RESERVE_ORIGINAL
	for (wbdata_pt i = rets; i < rets + actual_alloc; i++) {
		(*i) = 0;
	}
#endif

	return (wbany_pt) (rets);
}

wbaddr_t wb_allocext(wbsize_t request) {
	return wb_encode_address((wbdata_pt) wb_alloc(request));
}

#define wb_alloc_array_for(type,size) 	(type*)wb_alloc(wb_updiv(sizeof(type), sizeof(wbdata_t)) * size)
#define wb_alloc_for(type) 				wb_alloc_array_for(type,1)

void wb_free(wbany_pt target) {
	if (target == wb_null) return;
	wbdata_pt loc = ((wbdata_pt)target - wb_headsize);
	wbdata_pt ending = loc + loc[0] + wb_headsize;
	wb_alloced_mem -= loc[0];
	// Small verifications
	wb_assert(loc[0] == ending[0] && loc[1] == ending[1]);		// If Istaroth were here, we might have to turn this off
	wb_assert((loc[3] & wb_fixed_gmask) == wb_fixed_gverif);
	wb_assert((ending[3] & wb_fixed_gmask) == wb_fixed_gverif);
	loc[3] &= (~wb_allocated);
	ending[3] &= (~wb_allocated);
}

// Nahida said that not verifying whether it is an actual header might result in problems.
// But Rhindottir commented that we can proceed to do this.
void wb_freeaddr(wbaddr_t addr) {
	wbdata_pt loc = wb_decode_address(addr) - wb_headsize;
	wb_free(loc);
}

void wb_data_refer(wbsubdata_pt target) {
	target->refcount++;
}

bool wb_data_unrefer(wbsubdata_pt target) {
	target->refcount--;
	if (target->refcount == 0) {
		wb_free(target);
		return true;
	} else return false;
}

#define wb_mod_abs(x,m) ((x) > 0 ? (x) : ((x)+m))

wbdata_t wb_data_hash_int(const wbsubdata_pt target, wbdata_t hash_const1, wbdata_t hash_const2, wbdata_t hash_const3, wbdata_t hash_z) {
	wbdata_t hash_res = 0;
	for (wbaddr_t i = 0; i < target->len; i++) {
		hash_res = ((hash_res * hash_const1 % hash_const3) + (hash_const2 + wb_mod_abs(target->content[i] % hash_const3, hash_const3)) % hash_const3) % hash_const3;
	}
	return hash_res + hash_z;
}

// Usually, this will override hash conflicts, as new data tend to repeat
// Don't forget to recheck its hash value beforehand.
wbaddr_t wb_data_gethashaddr(const wbsubdata_pt target) {
	return (wbaddr_t)wb_data_hash_int(target, wb_hash1_const1, wb_hash1_const2, wb_hash1_const3, 0);
}

bool wb_data_compare(const wbsubdata_pt a, const wbsubdata_pt b) {
	return wb_data_hash_int(a, wb_hash2_const1, wb_hash2_const2, wb_hash2_const3, 0)
		== wb_data_hash_int(b, wb_hash2_const1, wb_hash2_const2, wb_hash2_const3, 0);
}

wbnamelist_pt wb_generate_namelist(wbsize_t len, wbuser_pt user, ...) {
	va_list va;
	va_start(va, user);
	wbnamelist_pt mem = wb_alloc_for(wbnamelist_t), mpv = wb_null, mst = wb_null;
	for (wbsize_t i = 0; i < len; i++) {
		mem = wb_alloc_for(wbnamelist_t);
		mem->part = va_arg(va, wbuser_pt);
		if (mpv != wb_null) mpv->next = mem;
		if (mst == wb_null) mst = mem;
		mpv = mem;
	}
	return mst;
}

wbnode_pt wb_create_node() {
	register wbnode_pt obj = wb_alloc_for(wbnode_t);
	register wbdes_pt odes = wb_alloc_for(wbdes_t);
	obj->father = wb_null;
	obj->descendant = odes;
	obj->descendant->node = wb_null;
	obj->descendant->next = wb_null;
	return obj;
}

void wb_link_node(wbnode_pt child, wbnode_pt father) {
	wb_assert(father != wb_null && child != wb_null);
	child->father = father;
	register wbdes_pt ndes = wb_alloc_for(wbdes_t);
	ndes->node = child;
	ndes->next = father->descendant;
	father->descendant = ndes;
}

wbsignal_t wb_unlink_node(wbnode_pt child) {
	wb_assert(child != wb_null);
	
	wbnode_pt father = child->father;
	if (father == wb_null) return 1;
	
	register wbdes_pt cdes = father->descendant, cpre = wb_null;
	bool ok = false;
	while (cdes != wb_null) {
		if (cdes->node == child) {
			ok = true;
			if (cpre == wb_null) {
				father->descendant = cdes->next;
			} else {
				father->descendant = cpre;
				cpre->next = cdes->next;
			}
			wb_free(cdes);
			break;
		}
		cpre = cdes;
		cdes = cdes->next;
	}
	if (!ok) {
		wb_failed(wb_earg);
	}
	if (father->descendant == wb_null) {
		father->descendant = wb_alloc_for(wbdes_t);
		father->descendant->next = father->descendant->next = wb_null;
	}
	return 1;
}

// User operations

/*
wb_linking(
	[in]		wbhandle_t			child
	[in]		wbhandle_t			father
) : void
Link in Weltsbaum. Handle permission required. No event record.
*/
wb_interface void wb_linking(const wbhandle_t child, const wbhandle_t father) {
	if (child.node == wb_null || father.node == wb_null || child.node->father != wb_null) {
		wb_failed_noret(wb_earg);
		return;
	}
	if ((child.perm & wb_handle_linkable) == wb_handle_linkable
		&& (father.perm & wb_handle_flinkable) == wb_handle_flinkable) {
		wb_link_node(child.node, father.node);
	}
	else {
		wb_failed_noret(wb_eperm);
		return;
	}
}

/*
wb_unlinking(
	[in]		wbhandle_t			handle
) : wbsignal_t
*/
wb_interface wbsignal_t wb_unlinking(const wbhandle_t handle) {
	if (handle.node == wb_null || handle.node->father == wb_null) {
		wb_failed(wb_earg);
	}
	if (handle.perm & wb_handle_unlinkable) {
		wb_unlink_node(handle.node);
	}
}

/*
wb_register_event(
	[in]		wbevent_pt			event
	[in]		wbnode_pt			father
) : void
Register new event. No permission restriction.
*/
wb_interface void wb_register_event(wbevent_pt event, wbnode_pt father) {
	register wbnode_pt eventnd = wb_create_node();
	eventnd->category = wb_cat_event;
	eventnd->object = event;
	event->resv = eventnd;
	wb_link_node(eventnd, father);
}

wbhandle_t wb_register_user_under(wbuser_pt target, wbnode_pt under) {
	if (!wb_checkperm(wb_current_user()->perm, wb_adduser)) {
		wb_failed_noret(wb_eperm);
		return {};
	}
	
	register wbnode_pt usernd = wb_create_node();
	usernd->category = wb_cat_user;
	usernd->object = target;
	target->resv = usernd;
	wb_link_node(usernd, under);
	
	wbhandle_pt ret = wb_alloc_for(wbhandle_t);	// On stack, but has to be assigned in this way
	ret->node = usernd;											// (for event recorder).
	ret->owner = wb_current_user();
	
	wb_prepare_handle(ret, wb_null);
	
	register wb_ecreateuser_pt userevent = wb_alloc_for(wb_ecreateuser_t);
	userevent->created_user = target;
	register wbevent_pt eventobj = wb_alloc_for(wbevent_t);
	eventobj->begin = eventobj->end = wb_system_time();
	eventobj->data = userevent;
	eventobj->participant = wb_generate_namelist(2, wb_current_user(), target);
	eventobj->result = ret;
	eventobj->event_type = wb_ecat_createuser;
	userevent->resv = eventobj;
	wb_register_event(eventobj, wb_const_heads[wb_gcreate]);
	
	return *ret;
}

/*
wb_register_user_with(
	[in]		wbuser_pt			target
	[in]		const wbuser_pt		freud
) :
	[out]		wbhandle_t 
Register new user object <target> to Weltsbaum under <freud>, returning the handle.
(e.g. Registering Dvalin under Barbatos)
Need wb_adduser permission.
<Event record>: add user creation event under gcreate.
*/
wb_interface wbhandle_t wb_register_user_with(wbuser_pt target, const wbuser_pt freud) {
	wb_assert(freud->resv != wb_null);
	return wb_register_user_under(target, (wbnode_pt) freud->resv);
}

/*
wb_register_user(
	[in]		wbuser_pt			target
	[in]		wbcategory_t		cat
) :
	[out]		wbhandle_t 
Register new user object <target> to Weltsbaum with type <cat>, returning the handle.
Need wb_adduser permission.
<Event record>: add user creation event under gcreate.
*/
wb_interface wbhandle_t wb_register_user(wbuser_pt target, wbcategory_t cat) {
	wb_assert(cat >= 0 && cat < wb_consthead_size);
	return wb_register_user_under(target, wb_const_heads[cat]);
}

wbsize_t wb_remove_user_intree(wbnode_pt cnode, wbuser_pt target) {
	wbsize_t ret = 0;
	bool flag = false;
	if (cnode->category == wb_cat_event) {
		wbevent_pt cobj = (wbevent_pt)(cnode->object);
		wbnamelist_pt wstart = cobj->participant, wpre = wb_null;
		while (wstart != wb_null) {
			if (wstart->part == target) {
				flag = true;
				if (wpre == wb_null) {
					cobj->participant = wstart->next;
				}
				else {
					wpre->next = wstart->next;
				}
			}
			wpre = wstart;
			wstart = wstart->next;
		}
		if (flag) {
			wb_process_event(cobj);
			ret++;
		}
	}
	wbdes_pt desc = cnode->descendant;
	while (desc != wb_null && desc->node != wb_null) {
		ret += wb_remove_user_intree(desc->node, target);
		desc = desc->next;
	}
	return ret;
}

/*
wb_remove_user(
	[in]		wbuser_pt			target
	[in]		bool				complete
	[in]		bool				unalloc
) :
	[out]		wbsize_t
Attempt to remove a user from Weltsbaum:
- if complete == false, the user will be moved to the 'deceased' area (wb_gey tree), the Ley Line.
  In this condition, if unalloc == true, the user's data area will be seized.
	return 1 for successful and 0 for unsuccessful.
	
- if complete == true, the system will attempt to remove the record of the user.
	return the number of modified event. This may take relatively extreme long time
	(sufficient for residents to notice!)
Note: in the user deletion, only the data segment contains the deleted user's info.
The deleted user is not considered a participant for integrity reasons.
Need wb_deluser permission.
<Event record>: add user creation event under gdel.
*/
wb_interface wbsize_t wb_remove_user(wbuser_pt target, bool complete, bool unalloc) {
	if (!wb_checkperm(wb_current_user()->perm, wb_deluser)) {
		wb_failed(wb_eperm);
	}
	if (target->resv == wb_null) {
		wb_failed(wb_ecrpt);
	}
	
	wbnode_pt treenode = (wbnode_pt) target->resv;
	wb_unlink_node(treenode);
	wb_link_node(treenode, wb_const_heads[wb_gey]);
	wbsize_t ret = 0;
	wbsize_pt retzusatz = wb_alloc_for(wbsize_t);			// Istaroth asked for this strange feature.
	
	if (!complete) wb_often {
		if (unalloc) wb_seldom {
			for (register wbaddr_t i = 0; i < target->alloc_size; i++) {
				if (target->alloc_data[i] != 0) {
					register wbsubdata_pt sub = (wbsubdata_pt) target->alloc_data[i];
					wb_data_unrefer(sub);
				}
			}
			wb_free(target->alloc_data);
			target->alloc_size = 0;
		}
		ret = 1;
	} else {
		if (!wb_checkperm(wb_current_user()->perm, wb_archon)) {
			wb_failed(wb_eperms);
		}
		ret = wb_remove_user_intree(wb_root, target);
	}
	
	register wb_edeluser_pt userevent = wb_alloc_for(wb_edeluser_t);
	userevent->complete = complete;
	userevent->unalloc = unalloc;
	userevent->deleted_user = target;
	register wbevent_pt eventobj = wb_alloc_for(wbevent_t);
	eventobj->begin = eventobj->end = wb_system_time();
	eventobj->data = userevent;
	eventobj->participant = wb_generate_namelist(1, wb_current_user());
	eventobj->event_type = wb_ecat_deluser;
	userevent->resv = eventobj;
	(*retzusatz) = ret;
	eventobj->result = retzusatz;
	wb_register_event(eventobj, wb_const_heads[wb_gdel]);
	
	return ret;
}

bool wb_register_data_under(wbsubdata_pt target, wbnode_pt father, wbhandle_pt accepter, bool force_create) {
	bool creating = true;
	wbsubdata_pt refs = wb_null;
	wbaddr_t haddr = wb_data_gethashaddr(target);
	wbdata_ppt hashes = wb_get_hashed(haddr);
	if (!force_create) wb_often {
		if ((*hashes)) wb_often {
			if (wb_data_compare((wbsubdata_pt)(*hashes), target)) wb_often {
				creating = false;
				refs = (wbsubdata_pt)(*hashes);
				wb_data_refer(refs);
			}
		}
	}
	if (creating) {
		(*hashes) = (wbdata_pt)target;
	}

	wbnode_pt npt = wb_alloc_for(wbnode_t);
	if (creating) {
		npt->category = wb_cat_datablock;
		npt->object = target;
	}
	else {
		npt->category = wb_cat_dataptr;
		npt->object = (wbsubdata_pt)(*wb_get_hashed(haddr));		// Always towards a subdata
	}
	wb_link_node(npt, father);

	accepter->node = npt;
	accepter->owner = wb_current_user();
	accepter->resv = wb_null;
	accepter->perm = wb_handle_linkable | wb_handle_unlinkable;
	return creating;
}

/*
wb_register_data(
	[in]		wbsubdata_pt		target
	[in]		wbcategory_t		cat
) :
	[out]		bool
Register data <target> in Weltsbaum in category <cat>. Returning whether the data
is worth reserving (false: can be released)
No event record or permission requirement.
*/
wb_interface bool wb_register_data(wbsubdata_pt target, wbcategory_t cat, wbhandle_pt accepter) {
	return wb_register_data_under(target, wb_const_heads[cat], accepter, false);
}

/*
wb_reserve_data(
	[in]		wbhandle_t			handle
) :
	[out]		wbsignal_t
Force to reserve a kind of data. Returning:
	- 0, if nothing need to be copied (already the data).
	- -1, if unsuccessful.
	- Otherwise, the length copied.
Require wb_writeall permission.
*/
wb_interface wbsignal_t wb_reserve_data(wbhandle_t handle) {
	if (!wb_checkperm(wb_current_user()->perm, wb_writeall)) {
		wb_failed(wb_eperm);
	}

	if (handle.node->category & wb_cat_data) wb_often {
		if ((handle.node->category & wb_cat_datablock) == wb_cat_datablock) wb_seldom {
			return 0;
		}
		else {
			wbsubdata_pt wsub = wb_alloc_for(wbsubdata_t);
			wbsubdata_pt origin = (wbsubdata_pt)handle.node->object;
			wsub->len = origin->len;
			wsub->refcount = 0;						// To be registered then!
			wsub->content = wb_alloc_array_for(wbdata_t, origin->len);
			for (wbaddr_t i = 0; i < origin->len; i++) {
				wsub->content[i] = origin->content[i];
			}
			wb_data_refer(wsub);
			wb_data_unrefer(origin);
			return wsub->len;
		}
	}
	else {
		wb_failed(wb_earg);
	}
}

/*
wb_remove_data(
	[in]		wbhandle_t		handle
) :
	[out]		bool
Remove data and return whether the data is free. Require handle permission (unlink).
*/
wb_interface bool wb_remove_data(wbhandle_t handle) {
	if (!(handle.perm & wb_handle_unlinkable)) {
		wb_failed_noret(wb_eperm);
		return false;
	}
	if (handle.node->category & wb_cat_data) {
		bool res = wb_data_unrefer((wbsubdata_pt)handle.node->object);
		wb_unlink_node(handle.node);
		return res;
	}
	else {
		wb_failed_noret(wb_earg);
		return false;
	}
}

// The final loader of Weltsbaum.

#ifndef WB_HIMMELS
void wb_tree_init() {
	wb_root = (wbnode_pt) wb_decode_address(wb_rootat);
	wb_root->category = wb_sysroot;
	wb_root->father = wb_null;
	for (register wbaddr_t i = 0; i < wb_consthead_size; i++) {
		wbnode_pt kalloc = wb_create_node();
		wb_const_heads[i] = kalloc;
		kalloc->category = wb_catroot;
		kalloc->object = wb_alloc_for(wbdata_t);
		*((wbdata_pt) kalloc->object) = i;
		wb_link_node(kalloc, wb_root);
	}
}
#endif /* WB_HIMMELS */

wb_kernel void wb_loader() {
	wb_assert(!(wb_loadstate & wb_loaded));
	wb_loadstate |= wb_loaded;
	
	wb_mem_init();
	wb_loadstate |= wb_mem_loaded; 
	
	wb_tree_init();
	wb_loadstate |= wb_tree_loaded;
}

#endif /* _WELTSBAUM_ */
