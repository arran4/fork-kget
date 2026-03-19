add_library(kget_putiofactory MODULE)

target_sources(kget_putiofactory PRIVATE
  putiofactory.cpp
  putiodialog.cpp
  kget_putiofactory.json
  ${kget_debug_SRCS}
)

target_link_libraries(kget_putiofactory kgetcore)

install(TARGETS kget_putiofactory DESTINATION ${KGET_PLUGIN_INSTALL_DIR})
