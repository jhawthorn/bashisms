#include "bashisms.h"
#include <ruby/version.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/utsname.h>

VALUE rb_mBashisms;

static struct timespec bashisms_start_time;

/* $RANDOM: 0-32767, just like bash */
static VALUE
bashisms_random_getter(ID id, VALUE *data)
{
    return rb_funcall(rb_mKernel, rb_intern("rand"), 1, INT2FIX(32768));
}

static void
bashisms_random_setter(VALUE val, ID id, VALUE *data)
{
    rb_funcall(rb_mKernel, rb_intern("srand"), 1, val);
}

/* $SECONDS: seconds since require "bashisms" */
static VALUE
bashisms_seconds_getter(ID id, VALUE *data)
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    long elapsed = now.tv_sec - bashisms_start_time.tv_sec;
    return LONG2FIX(elapsed);
}

static void
bashisms_seconds_setter(VALUE val, ID id, VALUE *data)
{
    long offset = NUM2LONG(val);
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    bashisms_start_time.tv_sec = now.tv_sec - offset;
    bashisms_start_time.tv_nsec = 0;
}

/* $EPOCHSECONDS: Unix timestamp as integer */
static VALUE
bashisms_epochseconds_getter(ID id, VALUE *data)
{
    struct timespec now;
    clock_gettime(CLOCK_REALTIME, &now);
    return LONG2FIX(now.tv_sec);
}

/* $EPOCHREALTIME: Unix timestamp with microseconds as float */
static VALUE
bashisms_epochrealtime_getter(ID id, VALUE *data)
{
    struct timespec now;
    clock_gettime(CLOCK_REALTIME, &now);
    double t = (double)now.tv_sec + (double)now.tv_nsec / 1000000000.0;
    return DBL2NUM(t);
}

/* $HOSTNAME */
static VALUE
bashisms_hostname_getter(ID id, VALUE *data)
{
    char buf[256];
    if (gethostname(buf, sizeof(buf)) == 0) {
        buf[sizeof(buf) - 1] = '\0';
        return rb_str_new_cstr(buf);
    }
    return rb_str_new_cstr("unknown");
}

/* $PPID: parent process ID */
static VALUE
bashisms_ppid_getter(ID id, VALUE *data)
{
    return PIDT2NUM(getppid());
}

/* $UID: real user ID */
static VALUE
bashisms_uid_getter(ID id, VALUE *data)
{
    return UIDT2NUM(getuid());
}

/* $EUID: effective user ID */
static VALUE
bashisms_euid_getter(ID id, VALUE *data)
{
    return UIDT2NUM(geteuid());
}

static VALUE
bashisms_bash_version_getter(ID id, VALUE *data)
{
    char buf[256];
    snprintf(buf, sizeof(buf), "4.1.2026(%s)-release (ruby)", ruby_version);
    return rb_str_new_cstr(buf);
}

static VALUE
bashisms_lineno_getter(ID id, VALUE *data)
{
    return INT2FIX(rb_sourceline());
}

static VALUE
bashisms_ostype_getter(ID id, VALUE *data)
{
    struct utsname buf;
    if (uname(&buf) == 0) {
        return rb_str_new_cstr(buf.sysname);
    }
    return rb_str_new_cstr("unknown");
}

static VALUE
bashisms_machtype_getter(ID id, VALUE *data)
{
    struct utsname buf;
    if (uname(&buf) == 0) {
        return rb_str_new_cstr(buf.machine);
    }
    return rb_str_new_cstr("unknown");
}

static VALUE
bashisms_columns_getter(ID id, VALUE *data)
{
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_col > 0) {
        return INT2FIX(w.ws_col);
    }
    return INT2FIX(80);
}

static VALUE
bashisms_lines_getter(ID id, VALUE *data)
{
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_row > 0) {
        return INT2FIX(w.ws_row);
    }
    return INT2FIX(24);
}

static VALUE
bashisms_set_global(VALUE self, VALUE name, VALUE value)
{
    rb_gv_set(StringValueCStr(name), value);
    return value;
}

RUBY_FUNC_EXPORTED void
Init_bashisms(void)
{
    rb_mBashisms = rb_define_module("Bashisms");

    clock_gettime(CLOCK_MONOTONIC, &bashisms_start_time);

    rb_define_virtual_variable("$RANDOM", bashisms_random_getter, bashisms_random_setter);
    rb_define_virtual_variable("$SECONDS", bashisms_seconds_getter, bashisms_seconds_setter);
    rb_define_virtual_variable("$EPOCHSECONDS", bashisms_epochseconds_getter, NULL);
    rb_define_virtual_variable("$EPOCHREALTIME", bashisms_epochrealtime_getter, NULL);
    rb_define_virtual_variable("$HOSTNAME", bashisms_hostname_getter, NULL);
    rb_define_virtual_variable("$PPID", bashisms_ppid_getter, NULL);
    rb_define_virtual_variable("$UID", bashisms_uid_getter, NULL);
    rb_define_virtual_variable("$EUID", bashisms_euid_getter, NULL);
    rb_define_virtual_variable("$BASH_VERSION", bashisms_bash_version_getter, NULL);
    rb_define_virtual_variable("$LINENO", bashisms_lineno_getter, NULL);
    rb_alias_variable(rb_intern("$IFS"), rb_intern("$;"));
    rb_define_virtual_variable("$OSTYPE", bashisms_ostype_getter, NULL);
    rb_define_virtual_variable("$MACHTYPE", bashisms_machtype_getter, NULL);
    rb_define_virtual_variable("$COLUMNS", bashisms_columns_getter, NULL);
    rb_define_virtual_variable("$LINES", bashisms_lines_getter, NULL);

    rb_define_module_function(rb_mBashisms, "set_global", bashisms_set_global, 2);
}
