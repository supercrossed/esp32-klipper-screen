#pragma once
/* Spool QR codes: parse a scanned label and hand the spool to a printer. */

typedef enum { SPOOL_CODE_OTHER = 0, SPOOL_CODE_SPOOL, SPOOL_CODE_FILAMENT } spool_code_t;
typedef enum {
    SPOOL_TARGET_NONE = 0,     /* offline, or no MMU and no Spoolman */
    SPOOL_TARGET_AFC,          /* SET_NEXT_SPOOL_ID */
    SPOOL_TARGET_HAPPY_HARE,   /* MMU_GATE_MAP NEXT_SPOOLID */
    SPOOL_TARGET_ACTIVE,       /* Moonraker active spool */
} spool_target_t;

spool_code_t   spool_code_parse(const char *text, int *id);
spool_target_t spool_scan_target(int printer_idx);
spool_target_t spool_scan_send(int printer_idx, int spool_id);   /* returns what it did */
