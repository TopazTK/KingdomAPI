#pragma once

#include <axa/common/axasound.h>
#include <axa/common/axaresource.h>

#include <kingdom2/common/win/taskwin.h>
#include <kingdom2/common/app.h>
#include <kingdom2/common/area.h>
#include <kingdom2/common/field.h>
#include <kingdom2/common/menu.h>
#include <kingdom2/common/region.h>
#include <kingdom2/common/saveram.h>
#include <kingdom2/common/title.h>
#include <kingdom2/common/world.h>

#include <kingdom2/harata/libdk/bgm.h>
#include <kingdom2/harata/libdk/commanddraw.h>
#include <kingdom2/harata/libdk/counter_info.h>
#include <kingdom2/harata/libdk/exp.h>
#include <kingdom2/harata/libdk/face.h>
#include <kingdom2/harata/libdk/field2dd.h>
#include <kingdom2/harata/libdk/gauge.h>
#include <kingdom2/harata/libdk/get_munny.h>
#include <kingdom2/harata/libdk/info_base.h>
#include <kingdom2/harata/libdk/information.h>
#include <kingdom2/harata/libdk/jumpeffect.h>
#include <kingdom2/harata/libdk/levelup_info.h>
#include <kingdom2/harata/libdk/lockon.h>
#include <kingdom2/harata/libdk/mask.h>
#include <kingdom2/harata/libdk/message_info.h>
#include <kingdom2/harata/libdk/missiongauge_info.h>
#include <kingdom2/harata/libdk/next_exp.h>
#include <kingdom2/harata/libdk/obj2d.h>
#include <kingdom2/harata/libdk/radar.h>
#include <kingdom2/harata/libdk/scis.h>
#include <kingdom2/harata/libdk/softreset.h>
#include <kingdom2/harata/libdk/sprite.h>
#include <kingdom2/harata/libdk/targetcamera.h>
#include <kingdom2/harata/libdk/timer_info.h>
#include <kingdom2/harata/libdk/treasure_info.h>
#include <kingdom2/harata/libdk/vsync.h>

#include <kingdom2/ishi/image.h>
#include <kingdom2/ishi/layout.h>

#include <kingdom2/naka/libkn/friend.h>
#include <kingdom2/naka/libkn/friend_saveram.h>
#include <kingdom2/naka/libkn/fvector.h>

#include <kingdom2/ohori/sound.h>
#include <kingdom2/ohori/transfer.h>

#include <kingdom2/ovl_shop/shop.h>

#include <kingdom2/ovl_title/title.h>
#include <kingdom2/ovl_title/new_game.h>

#include <kingdom2/pc/epic.h>
#include <kingdom2/pc/steam.h>
#include <kingdom2/pc/common.h>
#include <kingdom2/pc/converter.h>

#include <kingdom2/rikeda/pax.h>

#include <kingdom2/sasa/event.h>

#include <kingdom2/tozawa/camp_menu.h>
#include <kingdom2/tozawa/cmenu_comm.h>
#include <kingdom2/tozawa/cmenu_config.h>
#include <kingdom2/tozawa/cmenu_custom.h>
#include <kingdom2/tozawa/cmenu_data.h>
#include <kingdom2/tozawa/cmenu_equip.h>
#include <kingdom2/tozawa/cmenu_help.h>
#include <kingdom2/tozawa/cmenu_jiminy.h>
#include <kingdom2/tozawa/cmenu_top.h>
#include <kingdom2/tozawa/cmenu_tutorial.h>
#include <kingdom2/tozawa/item_info.h>
#include <kingdom2/tozawa/layfile.h>
#include <kingdom2/tozawa/layout.h>
#include <kingdom2/tozawa/light_cur.h>
#include <kingdom2/tozawa/menu_base.h>
#include <kingdom2/tozawa/menu_cur.h>
#include <kingdom2/tozawa/menu_item.h>
#include <kingdom2/tozawa/menu_sound.h>
#include <kingdom2/tozawa/menu_util.h>
#include <kingdom2/tozawa/party_info.h>
#include <kingdom2/tozawa/scroll_bar.h>
#include <kingdom2/tozawa/sel_hist.h>
#include <kingdom2/tozawa/select.h>
#include <kingdom2/tozawa/unit_load.h>

#include <kingdom2/worldmap/libretto.h>
#include <kingdom2/worldmap/lockoncamera.h>

#include <kingdom2/yasui/libys/antiform.h>
#include <kingdom2/yasui/libys/areainfo.h>
#include <kingdom2/yasui/libys/beadsvm.h>
#include <kingdom2/yasui/libys/binarc.h>
#include <kingdom2/yasui/libys/btlobj.h>
#include <kingdom2/yasui/libys/cachebuff.h>
#include <kingdom2/yasui/libys/collisiondata.h>
#include <kingdom2/yasui/libys/commandelem.h>
#include <kingdom2/yasui/libys/commandmenu.h>
#include <kingdom2/yasui/libys/enemy.h>
#include <kingdom2/yasui/libys/enemybase.h>
#include <kingdom2/yasui/libys/event.h>
#include <kingdom2/yasui/libys/fade.h>
#include <kingdom2/yasui/libys/file.h>
#include <kingdom2/yasui/libys/form_level.h>
#include <kingdom2/yasui/libys/friend.h>
#include <kingdom2/yasui/libys/gacha.h>
#include <kingdom2/yasui/libys/hardpad.h>
#include <kingdom2/yasui/libys/history.h>
#include <kingdom2/yasui/libys/indication.h>
#include <kingdom2/yasui/libys/item.h>
#include <kingdom2/yasui/libys/itemparam.h>
#include <kingdom2/yasui/libys/itempic.h>
#include <kingdom2/yasui/libys/itemtable.h>
#include <kingdom2/yasui/libys/limit.h>
#include <kingdom2/yasui/libys/limittable.h>
#include <kingdom2/yasui/libys/lockon.h>
#include <kingdom2/yasui/libys/magic.h>
#include <kingdom2/yasui/libys/member.h>
#include <kingdom2/yasui/libys/message.h>
#include <kingdom2/yasui/libys/messagedraw.h>
#include <kingdom2/yasui/libys/mission.h>
#include <kingdom2/yasui/libys/obj.h>
#include <kingdom2/yasui/libys/objentry.h>
#include <kingdom2/yasui/libys/party.h>
#include <kingdom2/yasui/libys/player.h>
#include <kingdom2/yasui/libys/playerparam.h>
#include <kingdom2/yasui/libys/pref.h>
#include <kingdom2/yasui/libys/progress.h>
#include <kingdom2/yasui/libys/sacrifice.h>
#include <kingdom2/yasui/libys/savepoint.h>
#include <kingdom2/yasui/libys/saveram.h>
#include <kingdom2/yasui/libys/sheet.h>
#include <kingdom2/yasui/libys/sora.h>
#include <kingdom2/yasui/libys/status.h>
#include <kingdom2/yasui/libys/target.h>
#include <kingdom2/yasui/libys/voice.h>
#include <kingdom2/yasui/libys/weapon.h>
#include <kingdom2/yasui/libys/summon.h>
#include <kingdom2/yasui/libys/mutex.h>
#include <kingdom2/yasui/libys/playercommand.h>
#include <kingdom2/yasui/libys/summontable.h>
#include <kingdom2/yasui/libys/objpart.h>
#include <kingdom2/yasui/libys/fieldcommand.h>