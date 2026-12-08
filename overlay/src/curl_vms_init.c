/* curl_vms_init.c - set C RTL feature switches before main() runs (OpenVMS).

   Called through LIB$INITIALIZE.  curl's mprintf writes a character at a
   time with fputc(), and the C RTL writes every call on an unbuffered stdout
   or stderr as a record of its own, so redirected to a file (PIPE ... > file,
   DEFINE SYS$OUTPUT, a batch log) "curl --version" came out as one record per
   character.  DECC$STDIO_CTX_EOL makes the RTL collect output up to the line
   terminator first.

   A feature is set only if the user has not defined the DECC$ logical name of
   the same name, so a site can still override it.  Linked into CURL.EXE by
   projects/vms/build_vms.com (patch 0014).

   Part of the OpenVMS port of curl; distributed under the curl license
   (see COPYING).  */

#ifndef __VAX

#include <stdlib.h>

int decc$feature_get_index(const char *name);
int decc$feature_set_value(int index, int mode, int value);

struct feature { const char *name; int value; };

static const struct feature features[] = {
  /* Collect output up to the line terminator before writing a record. */
  { "DECC$STDIO_CTX_EOL", 1 },
};

static void curl_vms_init(void)
{
  size_t i;
  for(i = 0; i < sizeof(features) / sizeof(features[0]); i++) {
    int index;
    if(getenv(features[i].name))
      continue;
    index = decc$feature_get_index(features[i].name);
    if(index >= 0)
      decc$feature_set_value(index, 1, features[i].value);
  }
}

/* Contribute curl_vms_init to the LIB$INITIALIZE table.  The table entries
   must be 32-bit pointers in a psect with these exact attributes.  */
#pragma nostandard
#pragma extern_model save
#pragma extern_model strict_refdef "LIB$INITIALIZE" nopic, con, rel, gbl, noshr, noexe, nowrt, novec, long
#if __INITIAL_POINTER_SIZE
# pragma __pointer_size __save
# pragma __pointer_size 32
#else
# pragma __required_pointer_size __save
# pragma __required_pointer_size 32
#endif
void (* const curl_vms_init_entry[])(void) = { curl_vms_init };
#if __INITIAL_POINTER_SIZE
# pragma __pointer_size __restore
#else
# pragma __required_pointer_size __restore
#endif

/* Reference LIB$INITIALIZE so the linker includes it in the image.  */
int LIB$INITIALIZE(void);
#pragma extern_model strict_refdef
int curl_vms_init_ref = (int)LIB$INITIALIZE;
#pragma extern_model restore
#pragma standard

#else  /* __VAX: no feature API in the oldest C RTLs; nothing to do */

int curl_vms_init_unused;

#endif
