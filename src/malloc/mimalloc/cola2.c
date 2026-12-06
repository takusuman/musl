/*
 * Some glue for mimalloc on musl.
 * Originally made by Nina Kolesová (q66) as a single file for mimalloc.
 * Adapted for musl 1.2.6 by Luiz Antônio Rangel (takusuman).
 */

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"

#include <stddef.h>
#include "pthread_impl.h"

/* chimera entrypoints */
extern int __malloc_replaced;
extern int __aligned_alloc_replaced;

/*
 * Opaque mi_heap_t and _mi_theap_empty in hope that the
 * compiler links it to the one inside mimalloc.o.
 */
typedef struct mi_heap_s mi_heap_t;
extern const mi_heap_t _mi_theap_empty;
extern void _mi_auto_process_init(void);
extern void _mi_thread_done(mi_heap_t *heap);
extern void *mi_malloc(size_t size);

void * const __malloc_tls_default = (void *)&_mi_theap_empty;

void __malloc_init(pthread_t p) {
	_mi_auto_process_init();
}

void __malloc_tls_teardown(pthread_t p) {
	/* if we never allocated on it, don't do anything */
	if (p->malloc_tls == (void *)&_mi_theap_empty)
		return;
	/* otherwise finalize the thread and reset */
	_mi_thread_done(p->malloc_tls);
	p->malloc_tls = (void *)&_mi_theap_empty;
}

/* we have nothing to do here, mimalloc is lock-free */
void __malloc_atfork(int who) {
	if (who < 0) {
	/* disable */
	} else {
	/* enable */
	}
}

/* we have no way to implement this AFAICT */
void __malloc_donate(char *a, char *b) { (void)a; (void)b; }

void *__libc_malloc_impl(size_t len) {
	return mi_malloc(len);
}
