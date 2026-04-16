#!/bin/bash

echo "========================================"
echo "   五子棋 - 一键编译运行 (macOS/Linux)"
echo "========================================"
echo

cd "$(dirname "$0")"

# 检测操作系统
OS="$(uname -s)"

# 颜色输出
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

info() { echo -e "${GREEN}[INFO]${NC} $1"; }
warn() { echo -e "${YELLOW}[WARN]${NC} $1"; }
error() { echo -e "${RED}[ERROR]${NC} $1"; }

# 检查 sudo 权限
check_sudo() {
    if [ "$EUID" -ne 0 ]; then
        if command -v sudo &> /dev/null; then
            SUDO="sudo"
        else
            error "需要 root 权限安装依赖"
            exit 1
        fi
    else
        SUDO=""
    fi
}

# 配置国内镜像源
setup_china_mirrors() {
    info "配置国内镜像加速..."
    
    if [ "$OS" = "Darwin" ]; then
        # Homebrew 使用清华镜像
        export HOMEBREW_BREW_GIT_REMOTE="https://mirrors.tuna.tsinghua.edu.cn/git/homebrew/brew.git"
        export HOMEBREW_CORE_GIT_REMOTE="https://mirrors.tuna.tsinghua.edu.cn/git/homebrew/homebrew-core.git"
        export HOMEBREW_BOTTLE_DOMAIN="https://mirrors.tuna.tsinghua.edu.cn/homebrew-bottles"
        export HOMEBREW_API_DOMAIN="https://mirrors.tuna.tsinghua.edu.cn/homebrew-bottles/api"
    fi
}

# macOS 安装依赖
install_macos_deps() {
    info "检测到 macOS 系统"
    setup_china_mirrors
    
    # 检查并安装 Homebrew (使用国内镜像)
    if ! command -v brew &> /dev/null; then
        warn "未找到 Homebrew，正在安装 (使用清华镜像)..."
        /bin/bash -c "$(curl -fsSL https://mirrors.tuna.tsinghua.edu.cn/git/homebrew/install/HEAD/install.sh)"
        
        # 配置 Homebrew 路径 (Apple Silicon vs Intel)
        if [ -f "/opt/homebrew/bin/brew" ]; then
            echo 'eval "$(/opt/homebrew/bin/brew shellenv)"' >> ~/.zprofile
            eval "$(/opt/homebrew/bin/brew shellenv)"
        elif [ -f "/usr/local/bin/brew" ]; then
            echo 'eval "$(/usr/local/bin/brew shellenv)"' >> ~/.zprofile
            eval "$(/usr/local/bin/brew shellenv)"
        fi
        
        if ! command -v brew &> /dev/null; then
            error "Homebrew 安装失败"
            echo "请手动安装: https://brew.sh"
            exit 1
        fi
    fi
    
    info "Homebrew 已就绪"
    
    # 安装 Qt6
    if ! brew list qt@6 &> /dev/null; then
        info "正在安装 Qt 6 (使用镜像加速)..."
        brew install qt@6
        if [ $? -ne 0 ]; then
            error "Qt 6 安装失败"
            exit 1
        fi
    else
        info "Qt 6 已安装"
    fi
    
    # 安装 CMake
    if ! command -v cmake &> /dev/null; then
        info "正在安装 CMake..."
        brew install cmake
        if [ $? -ne 0 ]; then
            error "CMake 安装失败"
            exit 1
        fi
    else
        info "CMake 已安装"
    fi
    
    # 设置 Qt 路径
    QT_PATH=$(brew --prefix qt@6)
    export PATH="$QT_PATH/bin:$PATH"
    export QT_DIR="$QT_PATH"
}

# Linux 配置镜像源
setup_linux_mirrors() {
    local distro=$1
    check_sudo
    
    case "$distro" in
        ubuntu|debian|linuxmint|pop)
            if ! grep -q "mirrors.aliyun.com\|mirrors.tuna.tsinghua.edu.cn\|mirrors.ustc.edu.cn" /etc/apt/sources.list 2>/dev/null; then
                warn "建议配置国内镜像源以加速下载"
                echo "可选镜像："
                echo "  阿里云: mirrors.aliyun.com"
                echo "  清华: mirrors.tuna.tsinghua.edu.cn"
                echo "  中科大: mirrors.ustc.edu.cn"
            fi
            ;;
        fedora|centos|rhel|rocky|almalinux)
            if command -v dnf &> /dev/null; then
                $SUDO dnf install -y dnf-plugins-core 2>/dev/null
            fi
            ;;
    esac
}

# Linux 安装依赖
install_linux_deps() {
    info "检测到 Linux 系统"
    check_sudo
    
    if [ -f /etc/os-release ]; then
        . /etc/os-release
        DISTRO=$ID
    else
        DISTRO="unknown"
    fi
    
    setup_linux_mirrors "$DISTRO"
    
    case "$DISTRO" in
        ubuntu|debian|linuxmint|pop)
            info "检测到 Debian/Ubuntu 系发行版"
            $SUDO apt-get update
            
            if ! dpkg -l 2>/dev/null | grep -q "qt6-base-dev"; then
                info "正在安装 Qt 6..."
                $SUDO apt-get install -y qt6-base-dev libgl1-mesa-dev
            else
                info "Qt 6 已安装"
            fi
            
            if ! command -v cmake &> /dev/null; then
                info "正在安装 CMake..."
                $SUDO apt-get install -y cmake
            else
                info "CMake 已安装"
            fi
            
            if ! command -v g++ &> /dev/null; then
                info "正在安装编译工具..."
                $SUDO apt-get install -y build-essential
            fi
            ;;
            
        fedora|rhel|centos|rocky|almalinux)
            info "检测到 RHEL/Fedora 系发行版"
            
            if command -v dnf &> /dev/null; then
                PKG_MGR="dnf"
            else
                PKG_MGR="yum"
            fi
            
            if ! rpm -q qt6-qtbase-devel &> /dev/null 2>&1; then
                info "正在安装 Qt 6..."
                $SUDO $PKG_MGR install -y qt6-qtbase-devel
            else
                info "Qt 6 已安装"
            fi
            
            if ! command -v cmake &> /dev/null; then
                info "正在安装 CMake..."
                $SUDO $PKG_MGR install -y cmake
            else
                info "CMake 已安装"
            fi
            
            $SUDO $PKG_MGR groupinstall -y "Development Tools" 2>/dev/null || \
            $SUDO $PKG_MGR install -y gcc-c++ make
            ;;
            
        arch|manjaro)
            info "检测到 Arch 系发行版"
            
            if ! grep -q "mirrors.tuna.tsinghua.edu.cn\|mirrors.ustc.edu.cn" /etc/pacman.d/mirrorlist 2>/dev/null; then
                warn "建议在 /etc/pacman.d/mirrorlist 顶部添加国内镜像"
            fi
            
            if ! pacman -Q qt6-base &> /dev/null 2>&1; then
                info "正在安装 Qt 6..."
                $SUDO pacman -S --noconfirm qt6-base
            else
                info "Qt 6 已安装"
            fi
            
            if ! command -v cmake &> /dev/null; then
                info "正在安装 CMake..."
                $SUDO pacman -S --noconfirm cmake
            else
                info "CMake 已安装"
            fi
            
            $SUDO pacman -S --noconfirm base-devel 2>/dev/null || true
            ;;
            
        opensuse*)
            info "检测到 openSUSE 发行版"
            
            if ! rpm -q qt6-base-devel &> /dev/null 2>&1; then
                info "正在安装 Qt 6..."
                $SUDO zypper install -y qt6-base-devel
            else
                info "Qt 6 已安装"
            fi
            
            if ! command -v cmake &> /dev/null; then
                info "正在安装 CMake..."
                $SUDO zypper install -y cmake
            else
                info "CMake 已安装"
            fi
            
            $SUDO zypper install -y -t pattern devel_basis
            ;;
            
        *)
            error "不支持的 Linux 发行版: $DISTRO"
            echo "请手动安装: qt6-base-dev cmake build-essential"
            exit 1
            ;;
    esac
}

# ========== 主流程 ==========

echo "[1/4] 检查并安装依赖..."

case "$OS" in
    Darwin)
        install_macos_deps
        ;;
    Linux)
        install_linux_deps
        ;;
    *)
        error "不支持的操作系统: $OS"
        exit 1
        ;;
esac

echo
echo "[2/4] 创建构建目录..."

if [ ! -d "gomoku" ]; then
    error "未找到 gomoku 目录，请确保在项目根目录运行此脚本"
    exit 1
fi

cd gomoku
mkdir -p build
cd build

echo "[3/4] 配置项目..."
if [ "$OS" = "Darwin" ]; then
    QT_PATH=$(brew --prefix qt@6 2>/dev/null || echo "/opt/homebrew/opt/qt@6")
    cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$QT_PATH"
else
    cmake .. -DCMAKE_BUILD_TYPE=Release
fi

if [ $? -ne 0 ]; then
    error "CMake 配置失败"
    echo "请检查 Qt 6 是否正确安装"
    exit 1
fi

echo "[4/4] 编译项目..."
CORES=$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
make -j"$CORES"

if [ $? -ne 0 ]; then
    error "编译失败"
    exit 1
fi

echo
echo "========================================"
echo -e "   ${GREEN}编译成功！正在启动游戏...${NC}"
echo "========================================"
echo

# 启动游戏
if [ "$OS" = "Darwin" ]; then
    if [ -d "gomoku.app" ]; then
        open gomoku.app
    elif [ -f "gomoku" ]; then
        ./gomoku &
    else
        error "未找到可执行文件"
        exit 1
    fi
else
    if [ -f "gomoku" ]; then
        ./gomoku &
    else
        error "未找到可执行文件"
        exit 1
    fi
fi

info "游戏已启动！"
