#let title = [
#import "@preview/modern-g7-32:0.2.0": gost, custom-title-template
#import "kubsu-university-temlate.typ" as local-title

#let data = json("profile.json")

#show: gost.with(
	title-template: custom-title-template.from-module(local-title),
  organization: (
    full: data.university,
    short: none,
  ),
  faculty: (full: data.faculty, short: none),
  department: (full: data.department, short: none),
  report-number: data.report-number,
  subject: data.subject,
  course: data.course,
  performer: (
    position: data.student.position,
    group: data.student.group,
    name: data.student.name
  ),
  approved-by: (
	  position: data.approved-by.position,
	  name: data.approved-by.name
  ),
  city: data.city
)

]
