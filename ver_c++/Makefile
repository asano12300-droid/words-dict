CXX      := g++
CXXFLAGS := -std=c++17 -O2 -I.
TARGET   := words
SRCS     := main.cpp grades.cpp
OBJS     := $(SRCS:.cpp=.o)

# .deb パッケージ設定
PKG_NAME    := words
PKG_VERSION := 1.3.3
ARCH        := $(shell dpkg --print-architecture)
PKG_DIR     := $(PKG_NAME)_$(PKG_VERSION)_$(ARCH)
DEB_FILE    := $(PKG_DIR).deb

.PHONY: all deb install clean

# 通常のローカルビルド（./words を生成）
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# .deb パッケージの作成
deb: $(TARGET)
	mkdir -p $(PKG_DIR)/DEBIAN
	mkdir -p $(PKG_DIR)/usr/bin
	mkdir -p $(PKG_DIR)/usr/words
	cp $(TARGET) $(PKG_DIR)/usr/bin/$(TARGET)
	chmod 755 $(PKG_DIR)/usr/bin/$(TARGET)
	printf "Package: $(PKG_NAME)\n\
Version: $(PKG_VERSION)\n\
Section: utils\n\
Priority: optional\n\
Architecture: $(ARCH)\n\
Maintainer: Developer <dev@example.com>\n\
Description: Eiken vocabulary management CLI tool\n\
 A command-line tool to add, search, and list Eiken vocabulary words.\n\n" > $(PKG_DIR)/DEBIAN/control
	printf "#!/bin/sh\nset -e\nmkdir -p /usr/words\nchmod 777 /usr/words\nexit 0\n" > $(PKG_DIR)/DEBIAN/postinst
	printf "#!/bin/sh\nset -e\nif [ \"\$$1\" = \"purge\" ]; then\n    rm -rf /usr/words\nfi\nexit 0\n" > $(PKG_DIR)/DEBIAN/postrm
	chmod 755 $(PKG_DIR)/DEBIAN/postinst $(PKG_DIR)/DEBIAN/postrm
	dpkg-deb --build --root-owner-group $(PKG_DIR)

	rm -r words_*_amd64
	mkdir ../release/v$(PKG_VERSION)
	mv words_*_amd64.deb ../release/v$(PKG_VERSION)
# ビルドした .deb をシステムにインストール
install: deb
	sudo apt install -y ./$(DEB_FILE)

# 生成物の削除
clean:
	rm -rf $(TARGET) $(OBJS) $(PKG_DIR) $(DEB_FILE)
