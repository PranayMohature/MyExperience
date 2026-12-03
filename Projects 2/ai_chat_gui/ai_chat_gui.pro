TEMPLATE = subdirs
CONFIG += ordered

SUBDIRS = \
    AiChatLib \
    AI_chat_Uperlogic

# The app depends on the lib
AI_chat_Uperlogic.depends = AiChatLib
