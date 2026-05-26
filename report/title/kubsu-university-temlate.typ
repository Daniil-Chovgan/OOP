#import "@preview/modern-g7-32:0.2.0": custom-title-template
#import custom-title-template: *

#let arguments(..args, year: auto) = {
  let args = args.named()
  args.organization = fetch-field(
    args.at("organization", default: none),
    default: (
      full: "Кубанский государственный университет"
    ),
    ("*full", "short"),
    hint: "организации",
  )

  args.faculty = fetch-field(
    args.at("faculty", default: none),
    ("full", "short"),
    default: (full: "", short: ""),
    hint: "факультета",
  )

  args.department = fetch-field(
    args.at("department", default: none),
    ("full", "short"),
    default: (full: "", short: ""),
    hint: "кафедры",
  )

  args.performer = fetch-field(
    args.at("performer", default: none),
    ("position", "group", "name"),
    default: (position: none, group: none, name: none),
    hint: "выполненных",
  )
  args.approved-by = fetch-field(
    args.at("approved-by", default: none),
    ("position", "name"),
    default: (position: none, name: none),
    hint: "согласования",
  )

  return args
}

#let template(
  organization: (
    full: "Кубанский государственный университет",
    short: none,
  ),
  faculty: (full: none, short: none),
  department: (full: none, short: none),
  report-type: "Отчёт",
  about: "по лабораторной работе",
  report-number: none,
  course: "Технологии программирования и работы на ЭВМ",
  subject: none,
  performer: (position: none, group: none, name: none),
  approved-by: (position: none, name: none),
) = {
	{
		set text(size: 14pt)
	  per-line(
	    force-indent: true,
	    indent: 15em,

	    (value: strong(organization.full), when-present: organization.full),
	    (value: strong(organization.short), when-present: organization.short),

	    (
	      value: strong(faculty.full),
	      when-rule: (faculty.full != none and faculty.short == none)
	    ),
	    (
	      value: [#strong(faculty.full) (#strong(faculty.short))],
	      when-present: (faculty.full, faculty.short),
	      rule: array.all
	    ),

	    (
	      value: strong(department.full),
	      when-rule: (department.full != none and department.short == none)
	    ),
	    (
	      value: [#strong(department.full) (#strong(department.short))],
	      when-present: (department.full, department.short),
	      rule: array.all
	    )
	  )
	}

  per-line(
    align: center,
    indent: 2fr,
    (value: text(size: 18pt, strong(report-type)), when-present: report-type),
    (
      value: about,
      when-rule: (about != none and report-number == none),
    ),
    (
      value: [#about №#report-number],
      when-present: (about, report-number),
    ),
    (value: [по курсу: «#course»]),
    (value: [Тема «#subject»], when-present: subject),
  )

  if (approved-by.name != none or performer.name != none) {
    grid(
      columns: (2fr, 0.8fr),
      row-gutter: 1.2em,
      [],
      grid.cell(
        // align: left,
        per-line(
          align: left,
          indent: 0em,

          (value: [*Выполнил*], when-present: performer.name),
          (
            value: [#performer.position гр. #performer.group],
            when-present: (performer.position, performer.group)
          ),
          (value: performer.name, when-present: performer.name),
        ),
      ),
      [],
      grid.cell(
        // align: left,
        per-line(
          align: left,
          indent: 10em,
          (value: [*Проверил*], when-present: approved-by.name),
          (
            value: [#approved-by.position\ #approved-by.name],
            when-present: (approved-by.position, approved-by.name)
          ),
          (
            value: approved-by.name,
            when-rule: (approved-by.name != none and approved-by.position == none)
          )
        )
      )
    )
  }

  // if performer != none {
  //   sign-field(
  //     performer.at("name", default: none),
  //     [Выполнил:\ #performer.at("position", default: none)],
  //     part: performer.at("part", default: none),
  //   )
  // }

  // v(1fr)
}
