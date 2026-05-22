set shell := ["bash", "-c"]
set quiet

## Metadata
name := "calcul"
##

## Directories
src := 'src'
include := 'include'
out := 'out'
bin := 'bin'
##

include_flags := '-I' + include
link_flags := '-lhtils -lSDL3 -lSDL3_ttf -lSDL3_image'

## Shared flags
shared_flags_debug := '-ggdb -g -Og -fsanitize=address,undefined,leak -fno-sanitize-recover=all -fno-omit-frame-pointer -fno-optimize-sibling-calls -fsanitize-address-use-after-scope -fno-common -std=gnu11'
shared_flags_release := '-O2 -std=gnu11'
##

## Link flags
release_link_flags := shared_flags_release + ' ' + link_flags
debug_link_flags := shared_flags_debug + ' ' + link_flags
##

## Static link flags
release_static_link_flags := shared_flags_release + ' -static -fPIC'
debug_static_link_flags := shared_flags_debug + ' -static -fPIC'
##

## Compile flags
release_compile_flags := shared_flags_release
debug_compile_flags := shared_flags_debug + ' -Wall -Wextra -Wpedantic -Wno-unused-parameter'
##

## Colors
red := "\\x1b[31m"
green := "\\x1b[32m"
yellow := "\\x1b[33m"
reset := "\\x1b[0m"
##

default:
    just --list

## Utilities

ensure-clay:
    [[ -d include/third-party ]] || mkdir -p include/third-party
    [[ -f include/third-party/clay.h ]] || \
      git clone https://github.com/nicbarker/clay.git --depth=1; \
      mv clay/clay.h include/third-party/; \
      rm -rf clay

clean:
    ! [[ -d {{ out }} ]] || rm -fr {{ out }}
    ! [[ -d {{ bin }} ]] || rm -fr {{ bin }}

bear:
    bear -- just compile debug force

view-htils-docs:
    #!/usr/bin/env bash

    TEMP=$(mktemp -d)
    echo \
    "hosts:
      "dev":
        listen:
          port: 8080
        paths:
          "/":
            file.dir: ./.shell-docs/htils
    http2-reprioritize-blocking-assets: ON
    " > $TEMP/h2o.yml

    h2o -c $TEMP/h2o.yml >/dev/null 2>&1 &
    disown

    echo -e "{{ green }}Docs should now be at{{ reset }} {{ red }}http://localhost:8080{{ reset }}!"
    echo -e "Don't forget to kill h2o after you're done reading!."

kill-htils-docs-server:
    -pkill h2o

## Compile

compile target="debug" force="dont_force" threads=num_cpus():
    #!/usr/bin/env bash
    shopt -s globstar

    [[ -d {{ src }} ]] || exit 0
    [[ -d {{ out }} ]] || mkdir -p {{ out }}

    # Variable for checking if we should compile.
    WILL_COMPILE=false

    check_flags() {
      if ! [[ -f {{ out }}/main-{{ target }}.o ]]; then
        WILL_COMPILE=true
        return
      fi

      if [[ {{ force }} == "force" || {{ force }} == "true" ]]; then
        WILL_COMPILE=true; echo -e "Compile: Forcing"; return
      fi

      for file in {{ src }}/**/*.c; do
        local current_out_file="$(basename "${file%.c}")-{{ target }}.o"

        if ! [[ -f {{ out }}/${current_out_file} ]]; then
          WILL_COMPILE=true; return
        fi
        if [[ $file -nt {{ out }}/${current_out_file} ]]; then
          WILL_COMPILE=true; return
        fi
      done
    }

    compile() {
      local file="$1"
      local current_out_file="$(basename "${file%.c}")-{{ target }}.o"

      if [[ "$file" -nt "$current_out_file" || {{ force }} == "true" || {{ force }} == "force" ]]; then
        echo -e "Compiling {{ green }}$file{{ reset }}..."
        [[ {{ target }} == "release" ]] || gcc {{ include_flags }} {{ debug_compile_flags }} -c "$file" -o "{{ out }}/${current_out_file}"
        [[ {{ target }} == "debug" ]] || gcc {{ include_flags }} {{ release_compile_flags }} -c "$file" -o "{{ out }}/${current_out_file}"
      fi
    }
    export -f compile
    check_flags

    if [[ ${WILL_COMPILE} == false ]]; then
      echo -e "Compile: Nothing to do"
      exit 0
    fi

    echo -e "Using {{ red }}{{ threads }}{{ reset }} threads"
    echo -e "Target: {{ green }}{{ target }}{{ reset }}"

    find {{ src }} -name "*.c" -print0 | xargs -0 -P{{ threads }} -n1 bash -c 'compile "$0"'

    echo -e "Compile: Compiling {{ green }}{{ target }}{{ reset }} complete"

## Link

link target="debug" static="dynamic":
    #!/usr/bin/env bash
    shopt -s globstar

    [[ -d {{ out }} ]] || just compile {{ target }}
    [[ -d {{ bin }} ]] || mkdir -p {{ bin }}

    # Variable for checking if we should link.
    WILL_LINK=false

    check_flags() {
      if [[ {{ target }} == "release" ]] && \
      [[ {{ static }} == "dynamic" || {{ static }} == "false" ]] && \
      ! [[ -f {{ bin }}/{{ name }} ]]; then
            WILL_LINK=true; return
      fi

      if [[ {{ target }} == "debug" ]] && \
      [[ {{ static }} == "dynamic" || {{ static }} == "false" ]] && \
      ! [[ -f {{ bin }}/{{ name }}-debug ]]; then
          WILL_LINK=true; return
      fi

      if [[ {{ static }} == "static" || {{ static }} == "true" ]] && \
      ! [[ -f {{ bin }}/{{ name }}-static ]]; then
          WILL_LINK=true; return
      fi

      for file in {{ out }}/*-{{ target }}.o; do
        if [[ {{ target }} == "debug" ]] && [[ $file -nt {{ bin }}/{{ name }}-debug ]]; then
          WILL_LINK=true; return
        fi

        if [[ {{ target }} == "release" ]] && [[ $file -nt {{ bin }}/{{ name }} ]]; then
          WILL_LINK=true; return
        fi

        if [[ {{ static }} == "static" || {{ static }} == "true" ]] && [[ $file -nt {{ bin }}/{{ name }}-static ]]; then
          WILL_LINK=true; return
        fi
      done
    }

    link() {
      if [[ {{ target }} == "debug" ]]; then
        gcc {{ out }}/*-debug.o {{ debug_link_flags }} -o {{ bin }}/{{ name }}-debug -fuse-ld=mold
        echo -e "Link: Linking {{ green }}{{ target }}{{ reset }} dynamically complete"
      fi

      if [[ {{ target }} == "release" ]]; then \
        gcc {{ out }}/*-release.o {{ release_link_flags }} -o {{ bin }}/{{ name }} -fuse-ld=mold
        strip --strip-all {{ bin }}/{{ name }}
        echo -e "Link: Linking {{ green }}{{ target }}{{ reset }} dynamically complete"
      fi

      if [[ {{ static }} == "static" || {{ static }} == "true" ]]; then
        gcc {{ out }}/*-release.o {{ release_static_link_flags }} -o {{ bin }}/{{ name }}-static -fuse-ld=mold
        strip --strip-all {{ bin }}/{{ name }}-static
        echo -e "Link: Linking {{ green }}{{ target }}{{ reset }} statically complete"
      fi
    }

    check_flags

    if [[ ${WILL_LINK} == false ]]; then
      echo -e "Link: Nothing to do"
      exit 0
    fi

    link

## Aliases

build target="debug" force="false" static="dynamic" threads=num_cpus():
    just compile {{ target }} {{ force }} {{ threads }}
    just link {{ target }} {{ static }}

release force="false" static="dynamic" threads=num_cpus():
    just build release {{ force }} {{ static }}  {{ threads }}

debug force="false" threads=num_cpus():
    just build debug {{ force }} dynamic {{ threads }}
