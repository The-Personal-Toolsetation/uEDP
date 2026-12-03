#ifndef __UEDP_PAL_PZSTO_H_
  #define __UEDP_PAL_PZSTO_H_

  #include <stddef.h>
  #include <stdint.h>
  #include "pal_core.h"

  typedef void* p_pzsto_file_t;

  typedef enum {
    PAL_STORAGE_READ       = 1U << 0,
    PAL_STORAGE_WRITE      = 1U << 1,
    PAL_STORAGE_CREATE     = 1U << 2,
    PAL_STORAGE_TRUNCATE   = 1U << 3
  } p_pzsto_open_flags_t;

  /* The application uses relative filenames. The platform backend chooses the
  * mounted medium/root directory and owns all FatFs/POSIX types. */
  RETR_STAT p_pzsto_mount(void);
  RETR_STAT p_pzsto_unmount(void);
  RETR_STAT p_pzsto_open(const char* name, uint32_t flags, p_pzsto_file_t* file);
  RETR_STAT p_pzsto_read(p_pzsto_file_t file, void* buffer, size_t capacity,
                            size_t* bytes_read);
  RETR_STAT p_pzsto_write(p_pzsto_file_t file, const void* buffer, size_t length,
                              size_t* bytes_written);
  RETR_STAT p_pzsto_close(p_pzsto_file_t* file);

#endif // __UEDP_PAL_PZSTO_H_
