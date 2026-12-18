var a = state_get()
if event_key() == 1
  a = a + 1
end
if event_key() == 2
  a = a - 1
end
if a > 63
  a = 63
end
if a < 0
  a = 0
end
state_set(a)
if system_language() == 'en'
  display_text(10,12,3,'WATER')
  display_text(10,169,2,'OK: SAVE')
end
if system_language() == 'es'
  display_text(10,12,3,'AGUA')
  display_text(10,169,2,'OK: GUARDAR')
end
display_progress(10,48,180,4,battery_percent())
display_text(10,78,6,str(a))
