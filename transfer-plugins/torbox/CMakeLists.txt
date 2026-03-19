add_library(kget_torboxfactory MODULE)

target_sources(kget_torboxfactory PRIVATE
  torboxfactory.cpp
  torboxdialog.cpp
  kget_torboxfactory.json
  ${kget_debug_SRCS}
)

target_link_libraries(kget_torboxfactory kgetcore)

install(TARGETS kget_torboxfactory DESTINATION ${KGET_PLUGIN_INSTALL_DIR})
