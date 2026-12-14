from export_typed_level_boundaries import export

SRC='''; a comment containing (, and a quoted ")" below
(define templates
  (static-lb-list
    (static-load-boundary :flags (player) :top 64 :bot -10 :points (0 3 10 4)
      :fwd (display level-a display) :bwd (display level-a #f))
    (static-load-boundary :flags (closed player) :top 19 :bot 0
      :points (2 -1 7 11 9 3) :bwd (checkpt "save;point)" #f))))'''
a,b=export(SRC)['records']
assert a['flags']==2 and b['flags']==3
assert a['points']==[[0.,3.],[10.,4.]] and b['points'][1]==[7.,11.]
assert a['forward']=={'cmd':3,'args':[{'symbol':'level-a'},{'symbol':'display'}]}
assert a['backward']['args'][1]=={'symbol':'#f'}
assert b['backward']=={'cmd':6,'args':[{'string':'save;point)'},{'symbol':'#f'}]}
assert export(SRC.replace('64','-64'))['records'][0]['top']==-64 # Preserve authored reversed intervals.
for bad in (SRC[:-1],SRC.replace('64','nan'),SRC.replace(':flags (player)',':flags (player player)'),
            SRC.replace('display level-a','unknown level-a'),SRC.replace('(0 3 10 4)','(0 3 10)'),
            SRC.replace('-10','-inf'),SRC.replace(':bot -10',':top -10'),SRC.replace('"save;point)"','bare')):
    try:export(bad)
    except (ValueError,TypeError):pass
    else:raise AssertionError('Malformed input accepted')
print('Typed source order, command semantics and 8 rejection cases verified.')
