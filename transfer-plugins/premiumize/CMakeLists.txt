add_library(kget_premiumizefactory MODULE)

target_sources(kget_premiumizefactory PRIVATE
  premiumizefactory.cpp
  premiumizedialog.cpp
  kget_premiumizefactory.json
  ${kget_debug_SRCS}
)

target_link_libraries(kget_premiumizefactory kgetcore)

install(TARGETS kget_premiumizefactory DESTINATION ${KGET_PLUGIN_INSTALL_DIR})
