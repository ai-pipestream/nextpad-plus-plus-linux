#ifndef DOCMAP_H
#define DOCMAP_H

#include <gtk/gtk.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Create the panel widget. */
GtkWidget *docmap_init(void);

/* The map widget. Its buffer is a private copy, not the editor document.
 * Semantic search uses this only to set indicator style on that view. */
GtkWidget *docmap_scintilla(void);

/* Retarget the map: copy the editor's content into the map's private
 * document and apply styles. The map must not share the editor document.
 * Scintilla's read-only flag is document-level and would make the real
 * file uneditable. */
void docmap_update(GtkWidget *sci);

/* Called from SCN_UPDATEUI: sync scroll position and redraw viewport rect. */
void docmap_sync_scroll(GtkWidget *sci);

/* Called from SCN_MODIFIED text changes: debounced re-copy (0.25 s,
 * macOS _scheduleContentUpdate parity). No-op unless the map is visible
 * and `sci` is the tracked editor. */
void docmap_notify_modified(GtkWidget *sci);

/* Show / hide the panel. */
void     docmap_set_visible(gboolean v);
gboolean docmap_is_visible(void);

#ifdef __cplusplus
}
#endif

#endif /* DOCMAP_H */
