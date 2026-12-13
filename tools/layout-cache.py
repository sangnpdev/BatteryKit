from pathlib import Path
p=Path('src/main.cpp');s=p.read_text(encoding='utf-8')
a=s.index('std::vector<Device> visible()');b=s.index('LayoutMotion layout;',a)
s=s[:a]+'''std::vector<Device> visibleCache;bool visibleDirty=true;
const std::vector<Device>& visible(){if(!visibleDirty)return visibleCache;visibleCache.clear();std::vector<std::pair<int,Device>> sorted;for(auto d:devices){auto p=preference(d.id);if(!p.visible||(config.hideUnknown&&!d.battery))continue;if(d.provider==L"Windows HID"&&!(d.usagePage==0xff02&&d.usage==2))continue;if(!p.alias.empty())d.name=p.alias;sorted.emplace_back(p.order,std::move(d));}std::stable_sort(sorted.begin(),sorted.end(),[](const auto&a,const auto&b){return a.first<b.first;});for(auto& item:sorted)visibleCache.push_back(std::move(item.second));visibleDirty=false;return visibleCache;}
'''+s[b:]
s=s.replace('auto v=visible();','const auto& v=visible();')
s=s.replace('app->devices=std::move(app->pending);','app->devices=std::move(app->pending);app->visibleDirty=true;')
s=s.replace('app->save();app->size();app->apply();','app->visibleDirty=true;app->save();app->size();app->apply();')
s=s.replace('state.config=loadConfig();','state.config=loadConfig();')
p.write_text(s,encoding='utf-8')
