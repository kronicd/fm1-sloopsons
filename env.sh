# fm1-simpsons: the build's tools from this folder (source it: . ./env.sh)
#   .toolchain/toolchain  JieLi's Linux toolchain (sh tools/get_toolchain.sh "$PWD/.toolchain")
#   .toolchain/ac79       the three AC79 SDK files the package needs (a sparse checkout)
#   .venv                 Python with Pillow (python3 -m venv .venv && .venv/bin/pip install Pillow)
_here="$(cd "$(dirname "${BASH_SOURCE:-$0}")" 2>/dev/null && pwd)"
[ -f "$_here/build.sh" ] || _here="$PWD"
export JIELI_TOOLCHAIN="$_here/.toolchain/toolchain"
export AC79_SDK="$_here/.toolchain/ac79"
export PATH="$_here/.venv/bin:$PATH"
[ -d /opt/local/lib ] && export DYLD_FALLBACK_LIBRARY_PATH="/opt/local/lib${DYLD_FALLBACK_LIBRARY_PATH:+:$DYLD_FALLBACK_LIBRARY_PATH}"
unset _here
